#include "image_decoder.h"
#include <iostream>

namespace ui {

// Basic implementation (unchanged)
std::unique_ptr<ImmutableBuffer> ImmutableBuffer::fromUint8List(const std::vector<uint8_t>& bytes) {
    struct ConcreteImmutableBuffer : public ImmutableBuffer {
        std::vector<uint8_t> data;
        ConcreteImmutableBuffer(std::vector<uint8_t> bytes) : data(std::move(bytes)) {}
        std::unique_ptr<ImmutableBuffer> clone() const override {
            return std::make_unique<ConcreteImmutableBuffer>(data); // Deep copy.
        }
    };
    return std::make_unique<ConcreteImmutableBuffer>(bytes);
}

} // namespace ui

// Mock implementation of Codec (using Asio for asynchronous operation)
class MockCodec : public ui::Codec {
public:
    MockCodec(asio::io_context& io_context, std::unique_ptr<ui::ImmutableBuffer> buffer)
        : io_context_(io_context), buffer_(std::move(buffer)) {}

    void asyncDecode(DecodeCallback callback) override {
        // Simulate asynchronous decoding using asio::post.  In a real
        // implementation, you'd use Asio's asynchronous file I/O or other
        // appropriate asynchronous operations.
        asio::post(io_context_, [this, callback]() {
            // Simulate some work (replace with actual decoding).
            std::this_thread::sleep_for(std::chrono::milliseconds(100));

            // Create a mock image.
            struct MockImage : public ui::Image {};
            auto frameInfo = std::make_unique<ui::FrameInfo>(std::make_unique<MockImage>());

            // Invoke the callback with the result.
            callback(DecodeResult::Success, std::move(frameInfo->image));
        });
    }

private:
    asio::io_context& io_context_;  // Reference to the io_context.
    std::unique_ptr<ui::ImmutableBuffer> buffer_;
};

// Mock implementation of PaintingBinding (using Asio)
class MockPaintingBinding : public PaintingBinding {
public:
    std::unique_ptr<ui::Codec> instantiateImageCodecWithSize(
        asio::io_context& io_context,
        const std::unique_ptr<ui::ImmutableBuffer>& buffer) override {

        return std::make_unique<MockCodec>(io_context, std::unique_ptr<ui::ImmutableBuffer>(buffer->clone()));
    }
};

PaintingBinding& PaintingBinding::getInstance() {
    static MockPaintingBinding instance;  // Use the mock implementation.
    return instance;
}

void decodeImageFromList(asio::io_context& io_context, const std::vector<uint8_t>& bytes, DecodeCallback callback) {
    std::unique_ptr<ui::ImmutableBuffer> buffer = ui::ImmutableBuffer::fromUint8List(bytes);
    PaintingBinding& binding = PaintingBinding::getInstance();
    std::unique_ptr<ui::Codec> codec = binding.instantiateImageCodecWithSize(io_context, buffer);

    // Initiate the asynchronous decoding.
    codec->asyncDecode(callback);
}