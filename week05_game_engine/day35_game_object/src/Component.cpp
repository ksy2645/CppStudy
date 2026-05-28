#include "Component.h"

void Component::SetOwner(GameObject *owner)
{
    mOwner = owner;
}

GameObject *Component::GetOwner() const
{
    return mOwner;
}
