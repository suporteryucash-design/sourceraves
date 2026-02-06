
#include <Windows.h>
#include <string>
#include <cstdarg>
#include <vector>

#include "SQLConnection.h"


bool SQLConnection::isInitialized = false;
std::string SQLConnection::m_ConnectionString;
CRITICAL_SECTION SQLConnection::m_Section;
SQLHENV SQLConnection::m_Environment = SQL_NULL_HENV;

SQLConnection::SQLConnection()
{
	if (isInitialized == false)
	{
		isInitialized = true;
		SQLSetEnvAttr(SQL_NULL_HENV, SQL_ATTR_CONNECTION_POOLING, (SQLPOINTER)SQL_CP_ONE_PER_DRIVER, 0);
		SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HENV, &m_Environment);
		SQLSetEnvAttr(m_Environment, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, SQL_IS_INTEGER);

		//pugi::xml_document Server;
		//Server.load_file("Server\\Server.xml");

		std::string Instance;
		std::string User;
		std::string Pass;

		char szInstance[32] = { 0 };
		char szUser[10] = { 0 };
		char szPass[10] = { 0 };

		GetPrivateProfileString("SQL", "SQLInstance", "", szInstance, 32, ".\\cServer\\ConfigSQL.ini");
		GetPrivateProfileString("SQL", "SQLUser", "", szUser, 10, ".\\cServer\\ConfigSQL.ini");
		GetPrivateProfileString("SQL", "SQLPass", "", szPass, 10, ".\\cServer\\ConfigSQL.ini");

		Instance.assign(szInstance, strlen(szInstance));
		User.assign(szUser, strlen(szUser));
		Pass.assign(szPass, strlen(szPass));

		if (Instance.empty() || User.empty() || Pass.empty())
		{
			throw std::exception("Não foi possível ler o arquivo Sql.ini.");
			return;
		}

		char szBuffer[512] = { 0 };
		sprintf_s(szBuffer, "DRIVER={SQL Server};SERVER=%s;UID=%s;PWD=%s;",
			Instance.c_str(), User.c_str(), Pass.c_str());

		InitializeCriticalSection(&m_Section);
		m_ConnectionString = szBuffer;
	}

	EnterCriticalSection(&m_Section);
	SQLAllocHandle(SQL_HANDLE_DBC, m_Environment, &m_Connection);
	SQLCHAR OutConnString[1024];
	switch (SQLDriverConnect(m_Connection, NULL,
		(SQLCHAR*)m_ConnectionString.c_str(),
		SQL_NTS, OutConnString, 1024, NULL, SQL_DRIVER_NOPROMPT))
	{
	case SQL_SUCCESS_WITH_INFO:
		ShowMessage(SQL_HANDLE_DBC, m_Connection);
		break;
	case SQL_INVALID_HANDLE:
	case SQL_ERROR:
		ShowMessage(SQL_HANDLE_DBC, m_Connection);
		break;
	default:
		break;
	}

	SQLSetConnectAttrA(m_Connection, SQL_LOGIN_TIMEOUT, (SQLPOINTER)5, 0);
	m_StatementClosed = true;
}

SQLConnection::~SQLConnection()
{
	if (!m_StatementClosed)
	{
		SQLFreeStmt(m_Statement, SQL_CLOSE);
		SQLCancel(m_Statement);
	}

	SQLDisconnect(m_Connection);
	SQLFreeHandle(SQL_HANDLE_DBC, m_Connection);
	LeaveCriticalSection(&m_Section);
}

bool SQLConnection::Prepare(const char * Query)
{
	if (!m_StatementClosed)
		SQLFreeStmt(m_Statement, SQL_CLOSE);

	SQLAllocHandle(SQL_HANDLE_STMT, m_Connection, &m_Statement);
	m_StatementClosed = false;

	m_Query = Query;
	if (SQLPrepare(m_Statement, (SQLCHAR*)m_Query.c_str(), SQL_NTS) == SQL_ERROR)
	{
		this->ShowMessage(SQL_HANDLE_STMT, m_Statement);
		return false;
	}

	return true;
}

bool SQLConnection::BindInputParameter(void * Parameter, const int Position, const SQLDataType DataType)
{
	int ValueType = 0;
	int ValueLen = 0;
	int SQLType = 0;
	switch (DataType)
	{
	case SQLDataType::Int16:
	{
		ValueType = SQL_C_SHORT;
		SQLType = SQL_SMALLINT;
	} break;
	case SQLDataType::Int32:
	{
		ValueType = SQL_C_LONG;
		SQLType = SQL_INTEGER;
	} break;
	case SQLDataType::Int64:
	{
		ValueType = SQL_C_SBIGINT;
		SQLType = SQL_BIGINT;
	} break;
	case SQLDataType::Float:
	{
		ValueType = SQL_C_FLOAT;
		SQLType = SQL_REAL;
	} break;
	case SQLDataType::Double:
	{
		ValueType = SQL_C_DOUBLE;
		SQLType = SQL_DOUBLE;
	} break;
	case SQLDataType::String:
	{
		ValueType = SQL_C_CHAR;
		SQLType = SQL_VARCHAR;
		ValueLen = strlen((const char*)Parameter);
	} break;
	case SQLDataType::DateTime:
	{
		ValueType = SQL_C_TIMESTAMP;
		SQLType = SQL_TYPE_TIMESTAMP;
	} break;
	}

	if (SQLBindParameter(m_Statement, Position, SQL_PARAM_INPUT, ValueType, SQLType, ValueLen, 0, Parameter, 0, NULL) == SQL_ERROR)
	{
		this->ShowMessage(SQL_HANDLE_STMT, m_Statement);
		return false;
	}

	return true;
}

bool SQLConnection::Execute()
{
	if (SQLExecute(m_Statement) == SQL_ERROR)
	{
		this->ShowMessage(SQL_HANDLE_STMT, m_Statement);
		return false;
	}
	return NextRow();
}

bool SQLConnection::GetData(void * Buffer, const size_t BufferSize, const int Position, const SQLDataType DataType)
{
	int ValueType = 0;
	long DataSize = 0;

	switch (DataType)
	{
	case SQLDataType::Int16:
	{
		ValueType = SQL_C_SHORT;
	} break;
	case SQLDataType::Int32:
	{
		ValueType = SQL_C_LONG;
	} break;
	case SQLDataType::Int64:
	{
		ValueType = SQL_C_SBIGINT;
	} break;
	case SQLDataType::Float:
	{
		ValueType = SQL_C_FLOAT;
	} break;
	case SQLDataType::Double:
	{
		ValueType = SQL_C_DOUBLE;
	} break;
	case SQLDataType::String:
	{
		ValueType = SQL_C_CHAR;
	} break;
	case SQLDataType::DateTime:
	{
		ValueType = SQL_C_TIMESTAMP;
	} break;
	case SQLDataType::Binary:
	{
		ValueType = SQL_C_BINARY;
	} break;
	}

	if (DataType == SQLDataType::DateTime)
	{
		SQL_TIMESTAMP_STRUCT TimeStamp = { 0 };
		if (SQLGetData(m_Statement, Position, ValueType, &TimeStamp, sizeof(TimeStamp), &DataSize) == SQL_ERROR)
		{
			this->ShowMessage(SQL_HANDLE_STMT, m_Statement);
			return false;
		}

		SYSTEMTIME * Time = (SYSTEMTIME*)Buffer;
		Time->wYear = TimeStamp.year;
		Time->wMonth = TimeStamp.month;
		Time->wDayOfWeek = 0;
		Time->wDay = TimeStamp.day;
		Time->wHour = TimeStamp.hour;
		Time->wMinute = TimeStamp.minute;
		Time->wSecond = TimeStamp.second;
		Time->wMilliseconds = (WORD)TimeStamp.fraction;
	}
	else
	{
		if (SQLGetData(m_Statement, Position, ValueType, Buffer, BufferSize, &DataSize) == SQL_ERROR)
		{
			this->ShowMessage(SQL_HANDLE_STMT, m_Statement);
			return false;
		}
	}

	return true;
}

bool SQLConnection::NextRow()
{
	if (!SQL_SUCCEEDED(SQLFetch(m_Statement)))
		return false;
	return true;
}

void SQLConnection::ShowMessage(const unsigned Type, const SQLHANDLE & Handle)
{
	/*SQLCHAR State[1024];
	SQLCHAR Msg[1024];*/
	//if (SQLGetDiagRec(Type, Handle, 1, State, NULL, Msg, 1024, NULL) == SQL_SUCCESS)
		//Log("SQLMessage: %s.\nSQLState: %s.\n", Msg, State);

	//if (!m_Query.empty())
		//Log("SQLQuery: %s.\n", m_Query.c_str());
}

bool SQLConnection::Select(SQLSelect & Buffer, const char * Query, ...)
{
	Buffer.clear();

	char Buff[1024] = { 0 };
	va_list Args = { 0 };
	va_start(Args, Query);
	vsprintf_s(Buff, Query, Args);
	va_end(Args);

	SQLAllocHandle(SQL_HANDLE_STMT, m_Connection, &m_Statement);
	m_StatementClosed = false;

	switch (SQLExecDirect(m_Statement, (SQLCHAR*)Buff, strlen(Buff)))
	{
	case SQL_SUCCESS_WITH_INFO:
		ShowMessage(SQL_HANDLE_STMT, m_Statement);
		break;
	case SQL_INVALID_HANDLE:
	case SQL_ERROR:
		ShowMessage(SQL_HANDLE_STMT, m_Statement);
		break;
	default:
		break;
	};

	SQLSMALLINT Columns;
	SQLNumResultCols(m_Statement, &Columns);

	char Output[8192] = { 0 };
	long OutLength = 0;
	int Rows = 1;
	int Cols = Columns;
	while (SQLFetch(m_Statement) == SQL_SUCCESS)
	{
		Buffer.resize(Rows);
		Buffer[Rows - 1].resize(Cols);
		for (int i = 0; i < Cols; i++)
		{
			memset(Output, 0, sizeof(Output));
			SQLGetData(m_Statement, i + 1, SQL_C_CHAR, Output, sizeof(Output), &OutLength);
			Buffer[Rows - 1][i] = std::string(Output);
		}
		Rows++;
	};

	SQLFreeHandle(SQL_HANDLE_STMT, m_Statement);
	m_StatementClosed = true;

	return Buffer.empty() == true ? false : true;
}

bool SQLConnection::Execute(const char * Query, ...)
{
	char Buff[1024] = { 0 };
	va_list Args = { 0 };
	va_start(Args, Query);
	vsprintf_s(Buff, Query, Args);
	va_end(Args);

	SQLAllocHandle(SQL_HANDLE_STMT, m_Connection, &m_Statement);
	m_StatementClosed = false;

	switch (SQLExecDirect(m_Statement, (SQLCHAR*)Buff, strlen(Buff)))
	{
	case SQL_SUCCESS_WITH_INFO:
		ShowMessage(SQL_HANDLE_STMT, m_Statement);
		break;
	case SQL_INVALID_HANDLE:
	case SQL_ERROR:
		ShowMessage(SQL_HANDLE_STMT, m_Statement);
		break;
	default:
		SQLFreeHandle(SQL_HANDLE_STMT, m_Statement);
		m_StatementClosed = true;
		return true;
		break;
	};
	SQLFreeHandle(SQL_HANDLE_STMT, m_Statement);
	m_StatementClosed = true;
	return false;
}

void SQLConnection::Release()
{
	if (isInitialized == true)
	{
		isInitialized = false;
		SQLFreeHandle(SQL_HANDLE_DBC, m_Connection);
		SQLFreeHandle(SQL_HANDLE_ENV, m_Environment);
		DeleteCriticalSection(&m_Section);
	}
}

bool SQLConnection::PrepareForData(const char * Query)
{
	ZeroMemory(&m_Data, sizeof(m_Data));
	return this->Prepare(Query);
}

bool SQLConnection::BindDataParameter(void * Parameter, const size_t Length)
{
	m_Data.MaxBufferSize = 8192;
	m_Data.BufferSize = Length;
	m_Data.SQLBufferSize = SQL_LEN_DATA_AT_EXEC(m_Data.BufferSize);
	m_Data.Buffer = Parameter;

	if (SQLBindParameter(m_Statement, 1, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_LONGVARBINARY,
		INT_MAX, 0, (SQLPOINTER)1, 0, &m_Data.SQLBufferSize) == SQL_ERROR)
	{
		this->ShowMessage(SQL_HANDLE_STMT, m_Statement);
		return false;
	}

	return true;
}

bool SQLConnection::ExecuteForData()
{
	Execute();

	PTR ParamID;
	SQLRETURN hResult = SQLParamData(m_Statement, &ParamID);
	if (hResult == SQL_NEED_DATA)
	{
		while (m_Data.MaxBufferSize > m_Data.BufferSize)
		{
			SQLPutData(m_Statement, m_Data.Buffer, m_Data.BufferSize);
			m_Data.MaxBufferSize -= m_Data.BufferSize;
		}

		hResult = SQLPutData(m_Statement, m_Data.Buffer, m_Data.MaxBufferSize);
	}

	if ((hResult != SQL_SUCCESS) && (hResult != SQL_SUCCESS_WITH_INFO))
	{
		this->ShowMessage(SQL_HANDLE_STMT, m_Statement);
		return false;
	}

	// Make final SQLParamData call.  
	hResult = SQLParamData(m_Statement, &ParamID);
	if ((hResult != SQL_SUCCESS) && (hResult != SQL_SUCCESS_WITH_INFO))
	{
		this->ShowMessage(SQL_HANDLE_STMT, m_Statement);
		return false;
	}

	return true;
}
