#pragma once

#include <string>

class ResourceOwner
{
public:
    ResourceOwner(const std::string &objName);
    ~ResourceOwner();

    void Use();
    bool IsOpened() const;
    void PrintStatus() const;

private:
    std::string mObjName;
    bool mIsOpened = false;
    bool mIsLocked = false;
};

class ScopeLock
{
public:
    ScopeLock(bool &isLocked, const std::string &objName);
    ~ScopeLock();

private:
    std::string mObjName;
    bool &mIsLocked;
};