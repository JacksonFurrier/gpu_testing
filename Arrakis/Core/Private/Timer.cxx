#include "Core/Public/Timer.h"

#include <algorithm>
#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>

TimeStat* TimeStat::instance = nullptr;

TimeStat::TimeStat(const std::string& aFilename, const std::string& aPerstantFile)
  : mRecord(true), mFilename(aFilename), mPerstantFile(aPerstantFile) {
    assert(instance == nullptr);
    instance = this;
}

void TimeStat::save(const std::map<TimerData, Stat>& data, const std::string& file) const {
    std::ofstream out(file.c_str());
    out << "Timer,Platform,Total time,Executions,Avg,Min,Max,data..." << std::endl;
    for (auto& [key, value] : data) {
        out << key.name << "," << key.platform << "," << value.total * unit << "," << value.count
            << "," << value.total * unit / value.count << "," << value.min * unit << ","
            << value.max * unit;
        for (const auto& l : key.data) {
            out << "," << l;
        }
        out << std::endl;
    }
}

TimeStat::~TimeStat() {
    instance = nullptr;
    if (mFilename != "") {
        save(mStats, mFilename);
    }
    if (mPerstantFile != "") {
        std::map<TimerData, Stat> stats = mStats;
        std::ifstream in(mPerstantFile.c_str());
        if (in.is_open()) {
            std::string s;
            std::getline(in, s);  // header line
            while (std::getline(in, s)) {
                std::stringstream ss(s);
                TimerData d;
                Stat stat;
                d.name = (std::getline(ss, s, ','), s);
                d.platform = (std::getline(ss, s, ','), s);
                stat.total = (std::getline(ss, s, ','), std::stof(s.c_str()) / unit);
                stat.count = (std::getline(ss, s, ','), std::stoi(s.c_str()));
                (std::getline(ss, s, ','));  //, std::stoi(s.c_str())/unit);
                stat.min = (std::getline(ss, s, ','), std::stoi(s.c_str()) / unit);
                stat.max = (std::getline(ss, s, ','), std::stoi(s.c_str()) / unit);
                while (std::getline(ss, s, ','))
                    d.data.push_back(s);
                bool found = false;
                for (auto& [key, value] : mStats) {
                    found |= key.name == d.name && key.platform == d.platform
                             && (key.data.size() != d.data.size() || key < d == d < key);
                }
                if (!found)
                    stats[d] = stat;
            }
        }
        in.close();
        save(stats, mPerstantFile);
    }
}

void TimeStat::record(const TimerData& key, const RecordData& data) {
    if (!mRecord)
        return;
    auto itr = mStats.find(key);
    if (itr == mStats.end()) {
        Stat s;
        s.count = 1;
        s.total = s.max = s.min = data.sec;
        mStats[key] = s;
    }
    else {
        auto& s = mStats[key];
        s.count++;
        s.total += data.sec;
        s.min = std::min(s.min, data.sec);
        s.max = std::max(s.max, data.sec);
    }
}

Timer::Timer(const TimerData& aData) : mIsRecorded(true), mData(aData) {
    start();
}

Timer::Timer() : mIsRecorded(false) {
    start();
}

Timer::~Timer() {
    stop();
}

void Timer::start() {
    stopped = false;
    mStartPoint = GetCurrent();
}

void Timer::stop() {
    if (stopped || TimeStat::getSingleton() == nullptr)
        return;
    stopped = true;
    if (mIsRecorded)
        TimeStat::getSingleton()->record(mData, {GetElapsed()});
}

double Timer::GetElapsed() const {
    Time::time_point vEnd = GetCurrent();
    std::chrono::duration<double> aDiff =
      std::chrono::duration_cast<std::chrono::duration<double>>(vEnd - mStartPoint);
    return aDiff.count();
}

Timer::Time::time_point Timer::GetCurrent() {
    return Time::now();
}

bool operator<(const TimerData& lhs, const TimerData& rhs) {
    if (lhs.name != rhs.name)
        return lhs.name < rhs.name;
    if (lhs.platform != rhs.platform)
        return lhs.platform < rhs.platform;
    assert(lhs.data.size() == rhs.data.size());
    for (uint32_t i = 0; i < lhs.data.size(); ++i) {
        if (lhs.data[i] != rhs.data[i])
            return lhs.data[i] < rhs.data[i];
    }
    return false;
}