#pragma once

#include <memory>
#include <chrono>
#include <iostream>
#include <fstream>
#include <string>

class ArrakisTimer {
public:

  enum TimeFlag {
    AVG = 1,
    MAX = 2,
    MIN = 4,
    SUM = 8,
    ALL = AVG + MAX + MIN + SUM
  };

  struct TimerData {
    std::string name;
    uint32_t id;
    std::string group;
    TimeFlag flags;
    TimerData(const std::string &aName) : name(aName), id(0), group(""), flags(ALL) {}
    TimerData(const std::string &aName, uint32_t aId) : name(aName), id(aId), group(""), flags(ALL) {}
    TimerData(const std::string &aName, const std::string &aGroup) : name(aName), id(0), group(aGroup), flags(ALL) {}
    TimerData(const std::string &aName, TimeFlag aFlag) : name(aName), id(0), group(""), flags(aFlag) {}
    TimerData(const std::string &aName, uint32_t aId, const std::string &aGroup) : name(aName), id(aId), group(aGroup), flags(ALL) {}
    TimerData(const std::string &aName, uint32_t aId, const std::string &aGroup, TimeFlag aFlag) : name(aName), id(aId), group(aGroup), flags(aFlag) {}
  };

  ArrakisTimer(const TimerData &data) : mData(data), mStopped(true) {Start();}
  ~ArrakisTimer() {Stop(true);}

  void Start();
  void Stop(bool aRecord = true);
  void Record(int aInstance = 0);
private:
  const TimerData mData;
  bool mStopped;

  std::chrono::system_clock::time_point mStart;
};

class ArrakisTimeManager {
public:

    typedef std::shared_ptr<ArrakisTimeManager> tTimePtr;
    typedef std::shared_ptr<const ArrakisTimeManager> tConstTimePtr;

    static tTimePtr GetInstance() { return mInstance; }

    ArrakisTimeManager(const std::string aFilename) : mFilename(aFilename) {mInstance = tTimePtr(this);}
    ~ArrakisTimeManager() {Save();}

    void Save() const {Save(mFilename);}
    void Save(const std::string &aFilename) const;
    void Record(const ArrakisTimer::TimerData &aData, std::chrono::duration<double> aDuration);
private:
    const std::string mFilename;

    static tTimePtr mInstance;
};