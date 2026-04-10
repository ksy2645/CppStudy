#pragma once

#include <vector>

class IntBuffer
{
public:
    IntBuffer(int size);
    ~IntBuffer();

    void FillValues(int value);
    void PrintValues() const;
    void SetValue(int idx, int value);
    int GetValue(int idx) const;

private:
    int *mData;
    int mSize;
};

class IntBufferUseVector
{
public:
    IntBufferUseVector(int size);
    ~IntBufferUseVector();

    void FillValues(int value);
    void PrintValues() const;
    void InsertValue(int value);
    void SetValue(int idx, int value);
    int GetValue(int idx) const;

private:
    std::vector<int> mData;
    int mSize;
};

class IntBufferAntiCopy
{
public:
    IntBufferAntiCopy(int size);
    ~IntBufferAntiCopy();
    IntBufferAntiCopy(const IntBufferAntiCopy &) = delete;
    IntBufferAntiCopy &operator=(const IntBufferAntiCopy &) = delete;

    void FillValues(int value);
    void PrintValues() const;
    void SetValue(int idx, int value);
    int GetValue(int idx) const;

private:
    int *mData;
    int mSize;
};

class IntBufferDeepCopy
{
public:
    IntBufferDeepCopy(int size);
    ~IntBufferDeepCopy();
    IntBufferDeepCopy(const IntBufferDeepCopy &rhs);
    IntBufferDeepCopy &operator=(const IntBufferDeepCopy &rhs);

    void FillValues(int value);
    void PrintValues() const;
    void SetValue(int idx, int value);
    int GetValue(int idx) const;

private:
    int *mData;
    int mSize;
};