#pragma once

class ArrakisComputeObject {
public:
	ArrakisComputeObject();
	virtual void Dispatch() const = 0;
	virtual ~ArrakisComputeObject();
protected:


private:

};