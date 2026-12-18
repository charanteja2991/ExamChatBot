#pragma once

#include <fstream>
#include <string>

#define loginfo Logger(logfile, 'i', __FILE__, __LINE__, __PRETTY_FUNCTION__)
#define logerr Logger(logfile, 'e', __FILE__, __LINE__, __PRETTY_FUNCTION__)
#define logwarn Logger(logfile, 'w', __FILE__, __LINE__, __PRETTY_FUNCTION__)
#define loginfo_FNSTART                                                                            \
    Logger(logfile, 'i', __FILE__, __LINE__, __PRETTY_FUNCTION__) << "Function start"
#define loginfo_FNEND                                                                              \
    Logger(logfile, 'i', __FILE__, __LINE__, __PRETTY_FUNCTION__) << "Function end"

extern std::ofstream logfile;

class Logger
{
    std::string level, filename, function_name;
    unsigned int line;
    std::ofstream &logfile;

    std::string get_current_time_stamp();

  public:
    Logger(std::ofstream &, char, const std::string &, int, const std::string &);

    template <typename data_type> Logger &operator<<(const data_type &data)
    {
        // logformat: [time & date] <filename> (line) 'function_name' [level] =
        // message
        logfile << "[" << get_current_time_stamp() << "] <" << filename << "> (" << line << ") '"
                << function_name << "' [" << level << "] = " << data << std::endl;

        return *this;
    }
};
