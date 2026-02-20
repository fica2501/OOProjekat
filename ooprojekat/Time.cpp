#include "Time.h"

void TimeCommand::execute(std::istringstream& iss) {

    std::string option;
    iss >> option;

    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);

    std::tm local_tm{};
#ifdef _WIN32
    localtime_s(&local_tm, &now_time);
#else
    localtime_r(&now_time, &local_tm);
#endif
    //if (option ==  "-h"){ std::cout << local_tm.tm_hour << "\n"; }
    char buffer[16];
    std::strftime(buffer, sizeof(buffer), "%H:%M:%S", &local_tm);
    std::cout << buffer << "\n";
}
