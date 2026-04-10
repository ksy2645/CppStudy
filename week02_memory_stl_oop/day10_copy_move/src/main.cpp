#include <iostream>

#include "IntBuffer.h"

void TakeByValue(IntBuffer buffer)
{
    std::cout << "------- inside TakeByValue ------\n";
    buffer.PrintValues();
    // mData has been Shallow Copy.
    // targetIntBuffer read memory that was already deleted.
    // and it cause to delete mData twice.
}

void TakeByConstReference(const IntBuffer &buffer)
{
    std::cout << "------- inside TakeByConstReference ------\n";
    buffer.PrintValues();
}

void TestShallowCopy()
{
    std::cout << "------- inside TestShallowCopy ------\n";
    const int bufferSize = 5;
    IntBuffer targetIntBuffer(bufferSize);
    {
        IntBuffer intBuffer(bufferSize);
        intBuffer.FillValues(5);
        intBuffer.PrintValues();

        targetIntBuffer = intBuffer;
    }

    targetIntBuffer.PrintValues();
    // mData has been Shallow Copy.
    // targetIntBuffer read memory that was already deleted.
    // and it cause to delete mData twice.
}

void TestIntBuffer()
{
    std::cout << "------- TestIntBuffer ------\n";
    const int bufferSize = 5;
    IntBuffer intBuffer(bufferSize);
    intBuffer.FillValues(5);
    // TakeByValue(intBuffer);
    TakeByConstReference(intBuffer);
    // TestShallowCopy();
}

// ------------------------------------------------

void TakeByValueIntBufferUseVector(IntBufferUseVector buffer)
{
    std::cout << "------- inside TakeByValueIntBufferUseVector ------\n";
    buffer.PrintValues();
}

void TakeByConstReferenceIntBufferUseVector(const IntBufferUseVector &buffer)
{
    std::cout << "------- inside TakeByConstReferenceIntBufferUseVector ------\n";
    buffer.PrintValues();
}

void TestIntBufferUseVectorSafeCopy()
{
    std::cout << "------- inside TestIntBufferUseVectorSafeCopy ------\n";
    const int bufferSize = 5;
    IntBufferUseVector targetIntBuffer(bufferSize);
    {
        IntBufferUseVector intBuffer(bufferSize);
        intBuffer.FillValues(5);
        intBuffer.PrintValues();

        targetIntBuffer = intBuffer;
    }

    targetIntBuffer.PrintValues();
}

void TestIntBufferUseVector()
{
    std::cout << "------- TestIntBufferUseVector ------\n";
    const int bufferSize = 6;
    IntBufferUseVector intBuffer(bufferSize);
    // intBuffer.InsertValue(2);
    // intBuffer.InsertValue(3);
    // intBuffer.InsertValue(5);
    // intBuffer.InsertValue(6);
    // intBuffer.InsertValue(7);
    intBuffer.PrintValues();
    intBuffer.FillValues(5);
    TakeByValueIntBufferUseVector(intBuffer);
    TakeByConstReferenceIntBufferUseVector(intBuffer);
    TestIntBufferUseVectorSafeCopy();
}

// ------------------------------------------------

// this is disable frome delete keyword.
void TakeByValueIntBufferAntiCopy(IntBufferAntiCopy buffer)
{
    std::cout << "------- inside TakeByValueIntBufferAntiCopy ------\n";
    buffer.PrintValues();
}

void TakeByConstReferenceIntBufferAntiCopy(const IntBufferAntiCopy &buffer)
{
    std::cout << "------- inside TakeByConstReferenceIntBufferAntiCopy ------\n";
    buffer.PrintValues();
}

void TestCopyIntBufferAntiCopy()
{
    std::cout << "------- TestCopyIntBufferAntiCopy ------\n";
    const int bufferSize = 5;
    IntBufferAntiCopy targetIntBuffer(bufferSize);
    {
        IntBufferAntiCopy intBuffer(bufferSize);
        intBuffer.FillValues(5);
        intBuffer.PrintValues();
        // this is disable frome delete keyword.
        // targetIntBuffer = intBuffer;
    }

    targetIntBuffer.PrintValues();
}

void TestIntBufferAntiCopy()
{
    const int bufferSize = 5;
    IntBufferAntiCopy intBuffer(bufferSize);
    intBuffer.FillValues(5);
    // this is disable frome delete keyword.
    // TakeByValueIntBufferAntiCopy(intBuffer);
    TakeByConstReferenceIntBufferAntiCopy(intBuffer);
    TestCopyIntBufferAntiCopy();
}

// ------------------------------------------------

void TakeByValueIntBufferDeepCopy(IntBufferDeepCopy buffer)
{
    std::cout << "------- inside TakeByValueIntBufferDeepCopy ------\n";
    buffer.PrintValues();
    buffer.FillValues(10);
    std::cout << "After FillValues(10)\n";
    buffer.PrintValues();
}

void TakeByConstReferenceIntBufferDeepCopy(const IntBufferDeepCopy &buffer)
{
    std::cout << "------- inside TakeByConstReferenceIntBufferDeepCopy ------\n";
    buffer.PrintValues();
}

void TestCopyIntBufferDeepCopy()
{
    std::cout << "------- inside TestCopyIntBufferDeepCopy ------\n";
    const int bufferSize = 5;
    IntBufferDeepCopy targetIntBuffer(bufferSize);
    {
        IntBufferDeepCopy intBuffer(bufferSize);
        intBuffer.FillValues(5);
        intBuffer.PrintValues();
        targetIntBuffer = intBuffer;
    }

    targetIntBuffer.PrintValues();
}

void TestIntBufferDeepCopy()
{
    std::cout << "------- TestIntBufferDeepCopy ------\n";
    const int bufferSize = 5;
    IntBufferDeepCopy intBuffer(bufferSize);
    intBuffer.FillValues(5);
    TakeByValueIntBufferDeepCopy(intBuffer);
    intBuffer.PrintValues();
    TakeByConstReferenceIntBufferDeepCopy(intBuffer);
    TestCopyIntBufferDeepCopy();
}

// ------------------------------------------------

int main()
{
    // TestIntBuffer();
    // TestIntBufferUseVector();
    // TestIntBufferAntiCopy();
    TestIntBufferDeepCopy();
    return 0;
}
