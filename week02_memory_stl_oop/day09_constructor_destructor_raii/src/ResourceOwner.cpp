#include <iostream>
#include <string>

#include "ResourceOwner.h"

ResourceOwner::ResourceOwner(const std::string &objName)
    : mObjName(objName)
{
    // std::cout << "----- ResourceOwner Construct -----\n";
    std::cout << "[" << mObjName << "] Opened\n";
    mIsOpened = true;
}

ResourceOwner::~ResourceOwner()
{
    // std::cout << "----- ResourceOwner destruct -----\n";
    std::cout << "[" << mObjName << "] Closed\n";
    mIsOpened = false;
}

void ResourceOwner::Use()
{
    if (mIsOpened == false)
    {
        std::cout << "[" << mObjName << "] Not Opened\n";
        return;
    }
    if (mIsLocked == true)
    {
        std::cout << "[" << mObjName << "] Already Locked\n";
        return;
    }
    ScopeLock scopeLock(mIsLocked, mObjName);
    std::cout << "[" << mObjName << "] Using Resource\n";
}

bool ResourceOwner::IsOpened() const
{
    return mIsOpened;
}

void ResourceOwner::PrintStatus() const
{
    // this is not good. this confuses programmers.
    // if (this == nullptr)
    // {
    //     std::cout << "nullptr access warning\n";
    //     return;
    // }
    std::cout << "------ ResourceOwner status ------\n";
    std::cout << "Name: " << mObjName << '\n';
    std::cout << "IsOpened: " << (mIsOpened ? "True" : "False") << '\n';
    std::cout << "IsLocked: " << (mIsLocked ? "True" : "False") << '\n';
}

ScopeLock::ScopeLock(bool &isLocked, const std::string &objName)
    : mIsLocked(isLocked), mObjName(objName)
{
    mIsLocked = true;
    std::cout << "[" << mObjName << "] scope locked\n";
}

ScopeLock::~ScopeLock()
{
    mIsLocked = false;
    std::cout << "[" << mObjName << "] scope unlocked\n";
}