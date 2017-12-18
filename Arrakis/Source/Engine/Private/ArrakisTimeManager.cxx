#include "ArrakisTimeManager.h"


void ArrakisTimer::Start() {
  mStart = std::chrono::system_clock::now();
  mStopped = false;
}

void ArrakisTimer::Stop(bool aRecord) {
  if (!mStopped) {
    if (aRecord) Record(1);
    mStopped = true;
  }
}
void ArrakisTimer::Record(int aInstance) {
  auto vEnd = std::chrono::system_clock::now();
  std::chrono::duration<double> elapsed_seconds = vEnd-mStart;
  ArrakisTimeManager::GetInstance()->Record(mData, elapsed_seconds);

  //std::cout << "elapsed time: " << elapsed_seconds.count() << "s\n";
}

void ArrakisTimeManager::Save(const std::string &aFilename) const {
    std::ofstream vOut(aFilename);
    if (!vOut.is_open()) {
        std::cout << "Could not save time statistics" << std::endl;
        return;
    }
    vOut.close();
}

void ArrakisTimeManager::Record(const ArrakisTimer::TimerData &aData, std::chrono::duration<double> aDuration)
{
    
}

ArrakisTimeManager::tTimePtr ArrakisTimeManager::mInstance;