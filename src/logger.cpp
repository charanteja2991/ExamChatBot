// logger.cpp

#include "logger.hpp"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

std::ofstream logfile("Application.log", std::ios::app);

#define loginfo Logger(logfile, 'i', __FILE__, __LINE__, __PRETTY_FUNCTION__)
#define logerr Logger(logfile, 'e', __FILE__, __LINE__, __PRETTY_FUNCTION__)
#define logwarn Logger(logfile, 'w', __FILE__, __LINE__, __PRETTY_FUNCTION__)
#define loginfo_FNSTART                                                                            \
    Logger(logfile, 'i', __FILE__, __LINE__, __PRETTY_FUNCTION__) << "Function start"
#define loginfo_FNEND                                                                              \
    Logger(logfile, 'i', __FILE__, __LINE__, __PRETTY_FUNCTION__) << "Function end"

/************************************************************************************************/

std::string Logger::get_current_time_stamp()
{
    /*************** COPIED FROM AI *********************/

    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;

    ss << std::put_time(std::localtime(&now_c), "%d-%m-%Y %H:%M:%S");
    return ss.str();

    /****************************************************/
}

/************************************************************************************************/

Logger::Logger(std::ofstream &logfile_, char c, const std::string &filename, int line,
               const std::string &function_name)
    : logfile(logfile_), filename(filename), line(line), function_name(function_name)
{
    switch (c)
    {
    case 'e':
    case 'E':
        level = "ERROR";
        break;
    case 'w':
    case 'W':
        level = "WARNING";
        break;
    case 'i':
    case 'I':
        level = "INFO";
    default:
    {
    }
    }
}

/************************************************************************************************/

/*template <typename data_type>
logger& logger::operator << (const data_type &data)
{
    // logformat: [time & date] <filename> (line) 'function_name' [level] =
message logfile << "[" << get_current_time_stamp() << "] <"
            << filename << "> ("
            << line << ") '"
            << function_name << "' ["
            << level << "] = "
            << data << std::endl;

    return *this;
}*/
