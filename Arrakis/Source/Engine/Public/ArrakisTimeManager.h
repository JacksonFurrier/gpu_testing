#pragma once

#include <memory>
#include <chrono>
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <vulkan/vulkan.h>

class ArrakisTimer {
public:

  struct TimerData {
    std::string name;
    std::string group;
    TimerData(const std::string &aName) : name(aName), group("") {}
    TimerData(const std::string &aName, const std::string &aGroup) : name(aName), group("") {} //group(aGroup) -> child statistics is not supported now
  };

  ArrakisTimer(const TimerData &data) : mData(data), mStopped(true) {Start();}
  ~ArrakisTimer() {Stop(true);}

  void Start();
  void Stop(bool aRecord = true);
  void Record();
  std::chrono::duration<double> GetCurrentTime() const;
private:
  const TimerData mData;
  bool mStopped;

  std::chrono::system_clock::time_point mStart;
};

class ArrakisTimeManager {
public:

  const std::string mSeparator = ";\t";
  const bool mWaitForDeviceEnabled;
  const VkDevice mDevice;

  typedef std::shared_ptr<ArrakisTimeManager> tTimePtr;
  typedef std::shared_ptr<const ArrakisTimeManager> tConstTimePtr;

  static ArrakisTimeManager* GetInstance() { return mInstance; }

  ArrakisTimeManager(const std::string aFilename, bool aWaitForDeviceEnabled, VkDevice aDevice) : mFilename(aFilename), mWaitForDeviceEnabled(aWaitForDeviceEnabled), mDevice(aDevice) {mInstance = this; std::cout<<"Time manager started"<<std::endl;}
  ~ArrakisTimeManager() {Save(); std::cout<<"Time manager closed"<<std::endl; if (mInstance == this) mInstance = nullptr;}

  void Save() const {Save(mFilename);}
  void Save(const std::string &aFilename) const;
  void Record(const ArrakisTimer::TimerData &aData, std::chrono::duration<double> aDuration);
  void Register(const ArrakisTimer::TimerData &aData, std::chrono::system_clock::time_point aStart);
  void UnRegister(const ArrakisTimer::TimerData &aData);
private:

  std::string formatSecond(double vSecond) const;

  struct ChildData {
    std::string name;
    uint32_t count;
    std::chrono::duration<double> duration;
    ChildData() : name(""), count(0), duration() {}
    ChildData(std::string aName) : name(aName), count(0), duration() {}
  };

  struct InstanceData {
    std::chrono::duration<double> duration;
    std::map<std::string, ChildData> childData;
  };

  struct RegistryNode {
    std::chrono::system_clock::time_point time;
    ArrakisTimer::TimerData data;
    std::vector<InstanceData> instances;
    RegistryNode() : time(), data("") {}
    RegistryNode(std::chrono::system_clock::time_point aTime, const ArrakisTimer::TimerData &aData) : time(aTime), data(aData) {}
  };

  struct StatData {
    double total; //avg = total / count
    double mint;
    double maxt;
    uint32_t count;
    StatData() : total(0), mint(0), maxt(0), count(0) {}
  };

  struct Statistics {
    StatData data;
    //child 
  };

  struct StatID {
    std::string name;
    uint32_t instance;
    StatID() {}
    StatID(std::string aName, uint32_t aInstance) : name(aName), instance(aInstance) {}
  };
  friend bool operator<(const ArrakisTimeManager::StatID &lhs, const ArrakisTimeManager::StatID &rhs);

  const std::string mFilename;
  static ArrakisTimeManager* mInstance;
  std::map<std::string, RegistryNode> mRegistry;
  std::map<StatID, Statistics> mStatistics;
};