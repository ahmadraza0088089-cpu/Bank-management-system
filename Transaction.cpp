#include "Transaction.h"

#include <iomanip>
#include <sstream>

namespace {

std::string formatDateTime(const std::chrono::system_clock::time_point& tp) {
    const std::time_t time = std::chrono::system_clock::to_time_t(tp);
    std::tm tm = *std::localtime(&time);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M");
    return oss.str();
}

}  // namespace

Transaction::Transaction(const std::string& type, double amt, double balanceAfter)
    : txType(type), amount(amt), balanceAfter(balanceAfter), date(std::chrono::system_clock::now()) {}

std::string Transaction::toString() const {
    const std::string dateStr = formatDateTime(date);
    const std::string sign = amount >= 0 ? "+" : "";

    std::ostringstream oss;
    oss << dateStr << " | " << std::left << std::setw(12) << txType << " | "
        << sign << std::fixed << std::setprecision(2) << std::setw(10) << amount
        << " | Balance: " << std::setw(10) << balanceAfter;
    return oss.str();
}
