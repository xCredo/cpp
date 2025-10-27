#include <iostream>
#include <iomanip>
#include <cassert>

namespace my_namespace {

class TimeSpan {
public:
    TimeSpan(int days = 0, int hours = 0, int minutes = 0, int seconds = 0)
        : total_seconds(days * 86400 + hours * 3600 + minutes * 60 + seconds) {}

    int getDays() const { return total_seconds / 86400; }
    int getHours() const { return (total_seconds % 86400) / 3600; }
    int getMinutes() const { return (total_seconds % 3600) / 60; }
    int getSeconds() const { return total_seconds % 60; }

    int getTotalSeconds() const { return total_seconds; }

    TimeSpan operator+(const TimeSpan& other) const {
        return TimeSpan(0, 0, 0, total_seconds + other.total_seconds);
    }

    TimeSpan operator-(const TimeSpan& other) const {
        return TimeSpan(0, 0, 0, total_seconds - other.total_seconds);
    }

    bool operator==(const TimeSpan& other) const {
        return total_seconds == other.total_seconds;
    }

    bool operator!=(const TimeSpan& other) const {
        return total_seconds != other.total_seconds;
    }

    bool operator<(const TimeSpan& other) const {
        return total_seconds < other.total_seconds;
    }

    bool operator<=(const TimeSpan& other) const {
        return total_seconds <= other.total_seconds;
    }

    bool operator>(const TimeSpan& other) const {
        return total_seconds > other.total_seconds;
    }

    bool operator>=(const TimeSpan& other) const {
        return total_seconds >= other.total_seconds;
    }

    friend std::ostream& operator<<(std::ostream& os, const TimeSpan& ts) {
        os << std::setw(2) << std::setfill('0') << ts.getDays() << "d "
           << std::setw(2) << std::setfill('0') << ts.getHours() << "h "
           << std::setw(2) << std::setfill('0') << ts.getMinutes() << "m "
           << std::setw(2) << std::setfill('0') << ts.getSeconds() << "s";
        return os;
    }

private:
    int total_seconds;
};

class Time {
public:
    Time(int seconds_since_epoch = 0) : seconds_since_epoch(seconds_since_epoch) {}

    Time operator+(const TimeSpan& span) const {
        return Time(seconds_since_epoch + span.getTotalSeconds());
    }

    Time operator-(const TimeSpan& span) const {
        return Time(seconds_since_epoch - span.getTotalSeconds());
    }

    TimeSpan operator-(const Time& other) const {
        return TimeSpan(0, 0, 0, seconds_since_epoch - other.seconds_since_epoch);
    }

    bool operator==(const Time& other) const {
        return seconds_since_epoch == other.seconds_since_epoch;
    }

    bool operator!=(const Time& other) const {
        return seconds_since_epoch != other.seconds_since_epoch;
    }

    bool operator<(const Time& other) const {
        return seconds_since_epoch < other.seconds_since_epoch;
    }

    bool operator<=(const Time& other) const {
        return seconds_since_epoch <= other.seconds_since_epoch;
    }

    bool operator>(const Time& other) const {
        return seconds_since_epoch > other.seconds_since_epoch;
    }

    bool operator>=(const Time& other) const {
        return seconds_since_epoch >= other.seconds_since_epoch;
    }

    friend std::ostream& operator<<(std::ostream& os, const Time& time) {
        int total_seconds = time.seconds_since_epoch;
        int days = total_seconds / 86400;
        int hours = (total_seconds % 86400) / 3600;
        int minutes = (total_seconds % 3600) / 60;
        int seconds = total_seconds % 60;

        os << std::setw(2) << std::setfill('0') << days << "d "
           << std::setw(2) << std::setfill('0') << hours << "h "
           << std::setw(2) << std::setfill('0') << minutes << "m "
           << std::setw(2) << std::setfill('0') << seconds << "s";
        return os;
    }

private:
    int seconds_since_epoch;
};

namespace literals {

TimeSpan operator""_d(unsigned long long days) {
    return TimeSpan(static_cast<int>(days), 0, 0, 0);
}

TimeSpan operator""_h(unsigned long long hours) {
    return TimeSpan(0, static_cast<int>(hours), 0, 0);
}

TimeSpan operator""_m(unsigned long long minutes) {
    return TimeSpan(0, 0, static_cast<int>(minutes), 0);
}

TimeSpan operator""_s(unsigned long long seconds) {
    return TimeSpan(0, 0, 0, static_cast<int>(seconds));
}

} // namespace literals

} // namespace my_namespace

void testTimeAndTimeSpan() {
    using namespace my_namespace;
    using namespace my_namespace::literals;

    Time t1(86400); // 1 day
    Time t2(172800); // 2 days

    TimeSpan ts1 = t2 - t1;
    assert(ts1.getTotalSeconds() == 86400);
    assert(ts1.getDays() == 1);
    assert(ts1.getHours() == 0);
    assert(ts1.getMinutes() == 0);
    assert(ts1.getSeconds() == 0);

    Time t3 = t1 + 1_h + 30_m;
    assert((t3 - t1).getTotalSeconds() == 5400);

    TimeSpan ts2 = 1_d + 2_h + 30_m + 15_s;
    TimeSpan ts3 = 1_d + 1_h + 15_m + 10_s;
    TimeSpan ts4 = ts2 - ts3;
    assert(ts4.getTotalSeconds() == 4505);

    assert(ts2 > ts3);
    assert(ts3 < ts2);
    assert(ts2 != ts3);
    assert(ts2 == ts2);

    std::cout<<t1<<'\n';

    std::cout << "All tests passed!" << std::endl;
}

int main() {
    testTimeAndTimeSpan();

    return 0;
}
