#pragma once

#include <chrono>
#include <fstream>
#include <map>
#include <string>
#include <vector>

#include "Core/export.h"

struct ARRAKIS_CORE_EXPORT TimerData
{
    std::string name;
    std::string platform;
    std::vector<std::string> data;
    TimerData() {}
    TimerData(const std::string& name, const std::string& platform,
              const std::vector<std::string>& data)
      : name(name), platform(platform), data(data) {}
};

bool operator<(const TimerData& lhs, const TimerData& rhs);

class ARRAKIS_CORE_EXPORT TimeStat
{
    const double unit = 1000;
    struct Stat
    {
        uint32_t count;
        double total;
        double min;
        double max;
    };
    static TimeStat* instance;
    bool mRecord;
    std::string mFilename;
    std::string mPerstantFile;
    std::map<TimerData, Stat> mStats;

    void save(const std::map<TimerData, Stat>& data, const std::string& file) const;

  public:
    struct RecordData
    {
        double sec;
    };

    static TimeStat* getSingleton() { return instance; }

    TimeStat(const std::string& aFilename = "", const std::string& aPerstantFile = "");
    ~TimeStat();

    void setRecording(bool enabled) { mRecord = enabled; }
    void record(const TimerData& key, const RecordData& data);
};

class ARRAKIS_CORE_EXPORT Timer
{
  public:
    using Time = std::chrono::high_resolution_clock;
    Timer(const TimerData& aData);
    Timer();
    ~Timer();

    void start();
    void stop();

    static Time::time_point GetCurrent();
    double GetElapsed() const;

  private:
    bool mIsRecorded;
    const TimerData mData;
    bool stopped;
    Time::time_point mStartPoint;
};
