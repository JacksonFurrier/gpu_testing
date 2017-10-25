#pragma once 
#include <string>

class ArrakisWindowHandler{
public:
	explicit ArrakisWindowHandler(const std::string& aWindowName, int aWidth, int aHeight)
        : mWindowName(aWindowName), mWidth(aWidth), mHeight(aHeight) {}

    virtual void InitWindow() = 0; //to rough constraint
    virtual void Quit() const = 0;

	virtual ~ArrakisWindowHandler(){}

protected:
	std::string mWindowName;
    int mWidth, mHeight;
};