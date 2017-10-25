#pragma once

class ArrakisObject
{
public:
	ArrakisObject() {}

	ArrakisObject(ArrakisObject&& aObject) {}

	ArrakisObject& operator=(ArrakisObject&& aOther)
	{
		return *this;
	}

	virtual void Compute() = 0;
	virtual void Render() {};

	virtual ~ArrakisObject() {};
};
