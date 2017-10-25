#pragma once

class ArrakisGUI
{
public:
	ArrakisGUI();

	virtual bool Initialize(void* aWindowHandle, void* aInstance) = 0;
	virtual void NewFrame() = 0;

	virtual ~ArrakisGUI();
};