#include "gtest/gtest.h"

#include "Circular_Buffer.h"

#define CIRCULAR_BUFFER_SIZE 10
#define PEEK_ARRAY_SIZE 5

class CircularBufferTests : public ::testing::Test {
protected:

    /// 
    void SetUp() override {
        const size_t circular_buffer_size = CIRCULAR_BUFFER_SIZE;
        const size_t peek_array_size = PEEK_ARRAY_SIZE;
        uint8_t* _circular_buffer_storage = (uint8_t *)calloc(circular_buffer_size, sizeof(uint8_t));

        // Initialize
        handle_ = Circular_Buffer_Init(_circular_buffer_storage, circular_buffer_size);
    }

    /// Tears down the allocator.
    void TearDown() override {
        Circular_Buffer_Free(handle_);
        handle_ = nullptr;
    }

protected:
    Cbuf_handle handle_;
};

TEST_F(CircularBufferTests, CircularBufferTests) {
    assert(handle_);
    ASSERT_TRUE(Circular_Buffer_Empty(handle_));
    ASSERT_FALSE(Circular_Buffer_Full(handle_));
    ASSERT_EQ(Circular_Buffer_Capacity(handle_), CIRCULAR_BUFFER_SIZE - 1);
}

TEST_F(CircularBufferTests, CircularBufferPUTGETTests)
{
    const size_t capacity = Circular_Buffer_Capacity(handle_);
    for (int i = 0; i < capacity; i++)
    {
        Circular_Buffer_Put(handle_, i);

        ASSERT_EQ(i + 1, Circular_Buffer_Size(handle_));
    }

    // Check overflow condition
    Circular_Buffer_Put(handle_, capacity);
    ASSERT_EQ(capacity, Circular_Buffer_Size(handle_));

    // Check get - we are expecting that one byte has been overwritten
    // so we should see that the data is [1..10] instead of [0..9]
    for (int i = 0; i < capacity; i++)
    {
        uint8_t data;
        Circular_Buffer_Get(handle_, &data);
        ASSERT_EQ(data, i + 1);
    }
}

TEST_F(CircularBufferTests, CircularBufferTRYPUTGETTests)
{
    int success;
    const size_t capacity = Circular_Buffer_Capacity(handle_);

    for (int i = 0; i < capacity; i++)
    {
        success = Circular_Buffer_Try_Put(handle_, i);
        ASSERT_EQ(success, 0);
        ASSERT_EQ(i + 1, Circular_Buffer_Size(handle_));
    }

    // Check overflow condition
    success = Circular_Buffer_Try_Put(handle_, capacity);
    ASSERT_EQ(success, -1);

    // Check get - we are expecting that the previous put failed,
    // so we should see that the data is [0..9]
    for (int i = 0; i < capacity; i++)
    {
        uint8_t data;
        Circular_Buffer_Get(handle_, &data);
        ASSERT_EQ(data, i);
    }
}

TEST_F(CircularBufferTests, CircularBufferFULLTests)
{
    const size_t capacity = Circular_Buffer_Capacity(handle_);

    for (int i = 0; i < capacity; i++)
    {
        ASSERT_FALSE(Circular_Buffer_Full(handle_));
        Circular_Buffer_Put(handle_, i);
    }

    ASSERT_TRUE(Circular_Buffer_Full(handle_));
}

TEST_F(CircularBufferTests, CircularBufferEMPTYTests)
{
    const size_t capacity = Circular_Buffer_Capacity(handle_);

    ASSERT_TRUE(Circular_Buffer_Empty(handle_));

    for (int i = 0; i < capacity; i++)
    {
        Circular_Buffer_Put(handle_, i);
        ASSERT_FALSE(Circular_Buffer_Empty(handle_));
    }
}

TEST_F(CircularBufferTests, CircularBufferGETMORETests)
{
    uint8_t data;

    // We will put one and read two

    Circular_Buffer_Put(handle_, 1);

    ASSERT_EQ(0, Circular_Buffer_Get(handle_, &data));
    ASSERT_EQ(data, 1);
    data = 0;
    ASSERT_EQ(-1, Circular_Buffer_Get(handle_, &data));
    ASSERT_EQ(data, 0);
}

TEST_F(CircularBufferTests, CircularBufferPEEKTests)
{
    const size_t capacity = Circular_Buffer_Capacity(handle_);
    uint8_t peek_data[PEEK_ARRAY_SIZE];

    // Fill the buffer
    for (int i = 0; i < capacity; i++)
    {
        Circular_Buffer_Put(handle_, i);
    }

    ASSERT_TRUE(Circular_Buffer_Full(handle_));

    int r = Circular_Buffer_Peek(handle_, peek_data, PEEK_ARRAY_SIZE);
    ASSERT_EQ(r, 0);
    ASSERT_TRUE(Circular_Buffer_Full(handle_)); // Data should remain

    for (int i = 0; i < PEEK_ARRAY_SIZE; i++)
    {
        ASSERT_EQ(peek_data[i], i);
    }

    for (int i = 0; i < capacity; i++)
    {
        uint8_t data;
        Circular_Buffer_Get(handle_, &data);
        ASSERT_EQ(data, i);
    }

    ASSERT_TRUE(Circular_Buffer_Empty(handle_));

    // Check empty case
    r = Circular_Buffer_Peek(handle_, peek_data, PEEK_ARRAY_SIZE);
    ASSERT_EQ(r, -1);

    // Check more than available
    for (int i = 0; i < 4; i++)
    {
        Circular_Buffer_Put(handle_, i);
    }
    r = Circular_Buffer_Peek(handle_, peek_data, PEEK_ARRAY_SIZE);
    ASSERT_EQ(r, -1);
}