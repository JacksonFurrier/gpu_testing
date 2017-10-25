#pragma once

class ArrakisComputePrimitive
{
public:
	ArrakisComputePrimitive(); //let default allocations supported
	virtual void AllocateResources() = 0;

	virtual ~ArrakisComputePrimitive();
private:
	ArrakisComputePrimitive(const ArrakisComputePrimitive& aPrimitive) = delete;
	ArrakisComputePrimitive& operator=(const ArrakisComputePrimitive&) = delete;

};