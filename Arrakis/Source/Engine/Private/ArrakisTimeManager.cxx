#include "ArrakisTimeManager.h"
#include <sstream>

void ArrakisTimer::Start() {
  mStart = std::chrono::system_clock::now();
  mStopped = false;
  //std::cout<<mData.name<<std::endl;
  ArrakisTimeManager::GetInstance()->Register(mData, mStart);
}

void ArrakisTimer::Stop(bool aRecord) {
  if (!mStopped) {
    if (aRecord) Record();
    mStopped = true;
    ArrakisTimeManager::GetInstance()->UnRegister(mData);
  }
}
void ArrakisTimer::Record() {
  if (ArrakisTimeManager::GetInstance()->mWaitForDeviceEnabled) vkDeviceWaitIdle(ArrakisTimeManager::GetInstance()->mDevice);
  auto vEnd = std::chrono::system_clock::now();
  std::chrono::duration<double> vDuration = vEnd-mStart;
  ArrakisTimeManager::GetInstance()->Record(mData, vDuration);
  mStart = std::chrono::system_clock::now();
}

std::chrono::duration<double> ArrakisTimer::GetCurrentTime() const {
  auto vEnd = std::chrono::system_clock::now();
  std::chrono::duration<double> vDuration = vEnd-mStart;
  return vDuration;
}

void ArrakisTimeManager::Save(const std::string &aFilename) const {
    std::ofstream vOut(aFilename);
    if (!vOut.is_open()) {
        std::cout << "Could not save time statistics" << std::endl;
        return;
    }
    vOut<<"Task name"<<mSeparator<<"total"<<mSeparator<<"avg"<<mSeparator<<"min"<<mSeparator<<"max"<<mSeparator<<"count"<<std::endl;
    for (auto vItr = mStatistics.begin(); vItr != mStatistics.end(); ++vItr) {
      vOut<<vItr->first.name<<"/"<<vItr->first.instance<<mSeparator<<
          formatSecond(vItr->second.data.total)<<mSeparator<<
          formatSecond(vItr->second.data.total/vItr->second.data.count)<<mSeparator<<
          formatSecond(vItr->second.data.mint)<<mSeparator<<
          formatSecond(vItr->second.data.maxt)<<mSeparator<<
          vItr->second.data.count<<std::endl;
    }
    vOut.close();
}

std::string ArrakisTimeManager::formatSecond(double vSecond) const
{
  uint32_t vMillisec = vSecond * 1000;
  std::stringstream ss;
  ss<<vMillisec<<"ms";
  return ss.str();
}

void ArrakisTimeManager::Record(const ArrakisTimer::TimerData &aData, std::chrono::duration<double> aDuration)
{
  //std::cout<<aData.name<<std::endl;
  auto vItr = mRegistry.find(aData.name);
  if (vItr == mRegistry.end()) {
    std::cout<<"ArrakisTimer/Error: Cannot record a non-registered timer: "<<aData.name<<std::endl;
    return;
  }
  if (vItr->second.instances.size() == 0) {
    std::cout<<"ArrakisTimer/Error: No instances are registered for timer: "<<aData.name<<std::endl;
  } else {
    InstanceData &vInstance = vItr->second.instances[vItr->second.instances.size()-1];
    vInstance.duration = aDuration;
  }
  vItr->second.instances.push_back(InstanceData());

  if (aData.group != "") {
    vItr = mRegistry.find(aData.group);
    if (vItr == mRegistry.end()) {
      std::cout<<"ArrakisTimer/Error: The parent timer is not active when the child timer is recorded (parent timer stopped too early?): "<<aData.name<<std::endl;
    } else {
      if (vItr->second.instances.size() == 0) {
        std::cout<<"ArrakisTimer/Error: No instances are registered for timer: "<<aData.group<<std::endl;
      } else {
        InstanceData &vInstance = vItr->second.instances[vItr->second.instances.size()-1];
        auto vChildItr = vInstance.childData.find(aData.name);
        if (vChildItr == vInstance.childData.end()) {
          vInstance.childData[aData.name] = ChildData(aData.name);
          vChildItr = vInstance.childData.find(aData.name); //could be done better
        }
        vChildItr->second.count++;
        vChildItr->second.duration += aDuration;
      }
    }
  }
}

void ArrakisTimeManager::Register(const ArrakisTimer::TimerData &aData, std::chrono::system_clock::time_point aStart) //may be called twice without Unregister
{
  //std::cout<<"register: "<<aData.name<<std::endl;
  mRegistry[aData.name] = RegistryNode(aStart, aData);
  if (aData.group != "") {
    auto vItr = mRegistry.find(aData.group);
    if (vItr == mRegistry.end()) {
      std::cout<<"ArrakisTimer/Error: The parent timer is not registered (child timer called before parent?): "<<aData.name<<" (child timer)"<<std::endl;
    }
  }
  mRegistry[aData.name].instances.push_back(InstanceData());
}

void ArrakisTimeManager::UnRegister(const ArrakisTimer::TimerData &aData)
{
  //std::cout<<"delete: "<<aData.name<<std::endl;
  auto vItr = mRegistry.find(aData.name);
  if (vItr == mRegistry.end()) {
    std::cout<<"ArrakisTimer/Error: Cannot unregister a non-existing timer: "<<aData.name<<std::endl;
  } else {
    for (uint32_t i = 0; i < vItr->second.instances.size()-1; ++i) { //the last one has not been recorded
      StatID vId(aData.name, i);
      auto vStatItr = mStatistics.find(vId);
      if (vStatItr == mStatistics.end()) {
        mStatistics[vId] = Statistics();
        vStatItr = mStatistics.find(vId);
      }
      double vDur = vItr->second.instances[i].duration.count();
      vStatItr->second.data.total += vDur;
      if (vStatItr->second.data.count == 0 || vStatItr->second.data.maxt < vDur) vStatItr->second.data.maxt = vDur;
      if (vStatItr->second.data.count == 0 || vStatItr->second.data.mint > vDur) vStatItr->second.data.mint = vDur;
      vStatItr->second.data.count++;
    }
    mRegistry.erase(vItr);
  }
}

ArrakisTimeManager *ArrakisTimeManager::mInstance;
bool operator<(const ArrakisTimeManager::StatID &lhs, const ArrakisTimeManager::StatID &rhs) {
  if (lhs.name < rhs.name) return true;
  if (lhs.name > rhs.name) return false;
  return lhs.instance <rhs.instance;
}