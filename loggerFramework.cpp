#include <bits/stdc++.h>
#include <chrono>
#include <ctime>
using namespace std;

enum class Level
{
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    FATAL
};

class Request
{
    Level level;
    string message;

public:
    Request(Level level, string message)
    {
        this->level = level;
        this->message = message;
    }
    Level getLevel()
    {
        return this->level;
    }
    string getMessage()
    {
        return this->message;
    }
};

class IFormatter
{
public:
    virtual string format(string text) = 0;
};

class DateTimeFormatter : public IFormatter
{
public:
    string getCurrentTimestamp()
    {
        auto now = std::chrono::system_clock::now();
        std::time_t now_time = std::chrono::system_clock::to_time_t(now);

        char buffer[100];
        std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now_time));

        return std::string(buffer);
    }

    string format(string text)
    {
        return getCurrentTimestamp() + " " + text;
    }
};

class Persistance
{
public:
    virtual void save(string text) = 0;
};

class Console : public Persistance
{
public:
    void save(string text)
    {
        cout << "CONSOLE:" << text << endl;
    }
};

class Database : public Persistance
{
public:
    void save(string text)
    {
        cout << text << "--> Saved to DB" << endl;
    }
};

class File : public Persistance
{
public:
    void save(string text)
    {
        cout << text << "--> Saved to File" << endl;
    }
};

class LevelHandler
{
protected:
    LevelHandler *next;

public:
    virtual void setNext(LevelHandler *handler)
    {
        this->next = handler;
    }
    virtual void logRequest(Request *request, Persistance *persistance, IFormatter *formatter) = 0;
};

class DEBUG : public LevelHandler
{
public:
    void logRequest(Request *request, Persistance *persistance, IFormatter *formatter)
    {
        if (request->getLevel() != Level::DEBUG)
        {
            if (this->next == nullptr)
            {
                cout << "Request can't be printed" << endl;
                return;
            }
            this->next->logRequest(request, persistance, formatter);
        }
        else
        {
            string msg = "DEBUG: " + request->getMessage();
            string formattedMsg = formatter->format(msg);
            persistance->save(formattedMsg);
        }
    };
};

class INFO : public LevelHandler
{
public:
    void logRequest(Request *request, Persistance *persistance, IFormatter *formatter)
    {
        if (request->getLevel() != Level::INFO)
        {
            if (this->next == nullptr)
            {
                cout << "Request can't be printed" << endl;
                return;
            }
            this->next->logRequest(request, persistance, formatter);
        }
        else
        {
            string msg = "INFO: " + request->getMessage();
            string formattedMsg = formatter->format(msg);
            persistance->save(formattedMsg);
        }
    };
};

class WARNING : public LevelHandler
{
public:
    void logRequest(Request *request, Persistance *persistance, IFormatter *formatter)
    {
        if (request->getLevel() != Level::WARNING)
        {
            if (this->next == nullptr)
            {
                cout << "Request can't be printed" << endl;
                return;
            }
            this->next->logRequest(request, persistance, formatter);
        }
        else
        {
            string msg = "WARNING: " + request->getMessage();
            string formattedMsg = formatter->format(msg);
            persistance->save(formattedMsg);
        }
    };
};

class ERROR : public LevelHandler
{
public:
    void logRequest(Request *request, Persistance *persistance, IFormatter *formatter)
    {
        if (request->getLevel() != Level::ERROR)
        {
            if (this->next == nullptr)
            {
                cout << "Request can't be printed" << endl;
                return;
            }
            this->next->logRequest(request, persistance, formatter);
        }
        else
        {
            string msg = "ERROR: " + request->getMessage();
            string formattedMsg = formatter->format(msg);
            persistance->save(formattedMsg);
        }
    };
};

class FATAL : public LevelHandler
{
public:
    void logRequest(Request *request, Persistance *persistance, IFormatter *formatter)
    {
        if (request->getLevel() != Level::FATAL)
        {
            if (this->next == nullptr)
            {
                cout << "Request can't be printed" << endl;
                return;
            }
            this->next->logRequest(request, persistance, formatter);
        }
        else
        {
            string msg = "FATAL: " + request->getMessage();
            string formattedMsg = formatter->format(msg);
            persistance->save(formattedMsg);
        }
    };
};

class Logger
{
    LevelHandler *handler;
    Persistance *persistance;
    map<Level, int> nameToPriority;
    map<int, LevelHandler *> priorToHandler;
    IFormatter *formatter;

public:
    Logger(map<Level, int> nameToPriority, map<int, LevelHandler *> priorToHandler)
    {
        this->nameToPriority = nameToPriority;
        this->priorToHandler = priorToHandler;
        for (int i = 0; i < nameToPriority.size() - 1; i++)
        {
            priorToHandler[i]->setNext(priorToHandler[i + 1]);
        }
    }
    void setConfiguration(Level handler, Persistance *persistance, IFormatter *formatter)
    {
        this->handler = priorToHandler[nameToPriority[handler]];
        this->persistance = persistance;
        this->formatter = formatter;
    }
    void logRequest(Request *request)
    {
        handler->logRequest(request, persistance, formatter);
    }
};

int main()
{
    map<int, LevelHandler *> priorToHandler;
    map<Level, int> nameToPriority;
    DEBUG *debug = new DEBUG();
    INFO *info = new INFO();
    WARNING *warning = new WARNING();
    ERROR *error = new ERROR();
    FATAL *fatal = new FATAL();
    priorToHandler[0] = debug;
    priorToHandler[1] = info;
    priorToHandler[2] = warning;
    priorToHandler[3] = error;
    priorToHandler[4] = fatal;
    nameToPriority[Level::DEBUG] = 0;
    nameToPriority[Level::INFO] = 1;
    nameToPriority[Level::WARNING] = 2;
    nameToPriority[Level::ERROR] = 3;
    nameToPriority[Level::FATAL] = 4;
    Logger *logger = new Logger(nameToPriority, priorToHandler);
    Console *console = new Console();
    Database *db = new Database();
    DateTimeFormatter *formatter = new DateTimeFormatter();
    logger->setConfiguration(Level::DEBUG, db, formatter);
    Request *request = new Request(Level::DEBUG, "Hello debug message");
    logger->logRequest(request);
}