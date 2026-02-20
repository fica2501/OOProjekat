#include "Date.h"

void DateCommand::execute(std::istringstream& iss) {
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);

    std::tm local_tm{};
#ifdef _WIN32
    localtime_s(&local_tm, &now_time);
#else
    localtime_r(&now_time, &local_tm);
#endif

    char buffer[16];
    std::strftime(buffer, sizeof(buffer), "%d.%m.%Y", &local_tm);
    std::cout << buffer << "\n";
}
