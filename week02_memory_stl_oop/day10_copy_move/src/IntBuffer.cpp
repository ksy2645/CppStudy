#include <iostream>

#include "IntBuffer.h"

IntBuffer::IntBuffer(int size)
    : mData(nullptr), mSize(size)
{
    if (mSize <= 0)
    {
        mSize = 1;
    }
    mData = new int[mSize];
}

IntBuffer::~IntBuffer()
{
    delete[] mData;
    mData = nullptr;
}

void IntBuffer::FillValues(int value)
{
    if (mData == nullptr)
    {
        return;
    }

    for (int ii = 0; ii < mSize; ++ii)
    {
        mData[ii] = value;
    }
}

void IntBuffer::PrintValues() const
{
    if (mData == nullptr)
    {
        return;
    }

    std::cout << "----- Print values -----\n";
    std::cout << "[";
    for (int ii = 0; ii < mSize; ++ii)
    {
        std::cout << mData[ii];
        if (ii != (mSize - 1))
        {
            std::cout << ", ";
        }
    }
    std::cout << "]\n";
}

void IntBuffer::SetValue(int idx, int value)
{
    if (mSize <= idx || idx < 0 || mData == nullptr)
    {
        std::cout << "SetValue Fail. idx: " << idx << ", value: " << value << '\n';
        return;
    }

    mData[idx] = value;
}

int IntBuffer::GetValue(int idx) const
{
    if (mSize <= idx || idx < 0 || mData == nullptr)
    {
        std::cout << "GetValue Fail. idx: " << idx << '\n';
        return 0;
    }

    return mData[idx];
}

// ------------------------------------------------

IntBufferUseVector::IntBufferUseVector(int size)
    : mSize(size)
{
    if (mSize <= 0)
    {
        mSize = 1;
    }
    mData.resize(mSize);
}

IntBufferUseVector::~IntBufferUseVector()
{
}

void IntBufferUseVector::FillValues(int value)
{
    if (mData.size() <= 0)
    {
        return;
    }

    for (int ii = 0; ii < mData.size(); ++ii)
    {
        mData[ii] = value;
    }
}

void IntBufferUseVector::PrintValues() const
{
    if (mData.size() <= 0)
    {
        return;
    }

    const int size = mData.size();
    std::cout << "----- Print values -----\n";
    std::cout << "[";
    for (int ii = 0; ii < size; ++ii)
    {
        std::cout << mData[ii];
        if (ii != (size - 1))
        {
            std::cout << ", ";
        }
    }
    std::cout << "]\n";
}
void IntBufferUseVector::InsertValue(int value)
{
    if (mSize <= mData.size())
    {
        return;
    }

    mData.emplace_back(value);
}

void IntBufferUseVector::SetValue(int idx, int value)
{
    if (mData.size() <= idx || idx < 0)
    {
        std::cout << "SetValue Fail. idx: " << idx << ", value: " << value << '\n';
        return;
    }

    mData[idx] = value;
}

int IntBufferUseVector::GetValue(int idx) const
{
    if (mData.size() <= idx || idx < 0)
    {
        std::cout << "GetValue Fail. idx: " << idx << '\n';
        return 0;
    }

    return mData[idx];
}

// ------------------------------------------------

IntBufferAntiCopy::IntBufferAntiCopy(int size)
    : mData(nullptr), mSize(size)
{
    if (mSize <= 0)
    {
        mSize = 1;
    }
    mData = new int[mSize];
}

IntBufferAntiCopy::~IntBufferAntiCopy()
{
    delete[] mData;
    mData = nullptr;
}

void IntBufferAntiCopy::FillValues(int value)
{
    if (mData == nullptr)
    {
        return;
    }

    for (int ii = 0; ii < mSize; ++ii)
    {
        mData[ii] = value;
    }
}

void IntBufferAntiCopy::PrintValues() const
{
    if (mData == nullptr)
    {
        return;
    }

    std::cout << "----- Print values -----\n";
    std::cout << "[";
    for (int ii = 0; ii < mSize; ++ii)
    {
        std::cout << mData[ii];
        if (ii != (mSize - 1))
        {
            std::cout << ", ";
        }
    }
    std::cout << "]\n";
}

void IntBufferAntiCopy::SetValue(int idx, int value)
{
    if (mSize <= idx || idx < 0 || mData == nullptr)
    {
        std::cout << "SetValue Fail. idx: " << idx << ", value: " << value << '\n';
        return;
    }

    mData[idx] = value;
}

int IntBufferAntiCopy::GetValue(int idx) const
{
    if (mSize <= idx || idx < 0 || mData == nullptr)
    {
        std::cout << "GetValue Fail. idx: " << idx << '\n';
        return 0;
    }

    return mData[idx];
}

// ------------------------------------------------

IntBufferDeepCopy::IntBufferDeepCopy(int size)
    : mData(nullptr), mSize(size)
{
    if (mSize <= 0)
    {
        mSize = 1;
    }
    mData = new int[mSize];
}

IntBufferDeepCopy::~IntBufferDeepCopy()
{
    delete[] mData;
    mData = nullptr;
}

IntBufferDeepCopy::IntBufferDeepCopy(const IntBufferDeepCopy &rhs)
    : mData(nullptr), mSize(rhs.mSize)
{
    mData = new int[mSize];
    for (int ii = 0; ii < mSize; ++ii)
    {
        mData[ii] = rhs.mData[ii];
    }
}

IntBufferDeepCopy &IntBufferDeepCopy::operator=(const IntBufferDeepCopy &rhs)
{
    if (this == &rhs)
    {
        return *this;
    }

    // before deepcopy, delete current mData.
    delete[] mData;

    mSize = rhs.mSize;
    mData = new int[mSize];
    for (int ii = 0; ii < mSize; ++ii)
    {
        mData[ii] = rhs.mData[ii];
    }

    return *this;
}

void IntBufferDeepCopy::FillValues(int value)
{
    if (mData == nullptr)
    {
        return;
    }

    for (int ii = 0; ii < mSize; ++ii)
    {
        mData[ii] = value;
    }
}

void IntBufferDeepCopy::PrintValues() const
{
    if (mData == nullptr)
    {
        return;
    }

    std::cout << "----- Print values -----\n";
    std::cout << "[";
    for (int ii = 0; ii < mSize; ++ii)
    {
        std::cout << mData[ii];
        if (ii != (mSize - 1))
        {
            std::cout << ", ";
        }
    }
    std::cout << "]\n";
}

void IntBufferDeepCopy::SetValue(int idx, int value)
{
    if (mSize <= idx || idx < 0 || mData == nullptr)
    {
        std::cout << "SetValue Fail. idx: " << idx << ", value: " << value << '\n';
        return;
    }

    mData[idx] = value;
}

int IntBufferDeepCopy::GetValue(int idx) const
{
    if (mSize <= idx || idx < 0 || mData == nullptr)
    {
        std::cout << "GetValue Fail. idx: " << idx << '\n';
        return 0;
    }

    return mData[idx];
}