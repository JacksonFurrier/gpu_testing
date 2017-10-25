#pragma once
#include "ArrakisComponent.h"
#include <vector>

class ArrakisCNSPolynomialComponent : public ArrakisComponent
{
public:
    ArrakisCNSPolynomialComponent();
    ArrakisCNSPolynomialComponent(uint64_t aUID);

    void Register() final override; //fire off this function when owning entity is registered

	void Update() final override;

private:
    uint64_t mID;
};
