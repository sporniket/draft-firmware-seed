// future source header cartridge

// Phase 1 : a blink style project
// Using direct gpio access

#include <cstdint>
#include <memory>

#include "pico/stdlib.h"
#include "cmspk/animval.hpp"
#include "cmspk/iopins.hpp"

using cmspk::animval::AnimatedBool ;
using cmspk::iopins::BinaryInputPin;
using cmspk::iopins::BinaryOutputPin;
using cmspk::iopins::IoDirection;
using cmspk::iopins::IoFailureReason;


class DummyBinaryOutputPin : public BinaryOutputPin {
public:
    virtual ~DummyBinaryOutputPin() noexcept {}
    DummyBinaryOutputPin(uint8_t id) noexcept : BinaryOutputPin(id) {}

private:
    virtual std::expected<void, IoFailureReason> checkWritability() noexcept {
        return std::expected<void, IoFailureReason>();
    }
    virtual std::expected<void, IoFailureReason> doWrite(const bool value) noexcept {
        return std::expected<void, IoFailureReason>();
    }
} ;

class NativePicoBinaryOutputPin : public BinaryOutputPin {
public:
    virtual ~NativePicoBinaryOutputPin() noexcept {}
    NativePicoBinaryOutputPin(uint8_t id) noexcept : BinaryOutputPin(id) {}

private:
    virtual std::expected<void, IoFailureReason> checkWritability() noexcept {
        return std::expected<void, IoFailureReason>();
    }
    virtual std::expected<void, IoFailureReason> doWrite(const bool value) noexcept {
        gpio_put(getPinId(), value);
        return std::expected<void, IoFailureReason>();
    }
} ;

class NativePicoBinaryInputPin : public BinaryInputPin {
public:
    virtual ~NativePicoBinaryInputPin() noexcept {}
    NativePicoBinaryInputPin(uint8_t id) noexcept : BinaryInputPin(id) {}

    private:
    virtual std::expected<void, IoFailureReason> checkReadability() noexcept {
        return std::expected<void, IoFailureReason>();
    }

    virtual std::expected<bool, IoFailureReason> doRead() noexcept {
      return 0 != gpio_get(getPinId());
    }

};

// Pico W devices use a GPIO on the WIFI chip for the LED,
// so when building for Pico W, CYW43_WL_GPIO_LED_PIN will be defined
#ifdef CYW43_WL_GPIO_LED_PIN
#include "pico/cyw43_arch.h"
class Cyw43PicoBinaryOutputPin : public BinaryOutputPin {
public:
    virtual ~NativePicoBinaryOutputPin() noexcept {}
    NativePicoBinaryOutputPin(uint8_t id) noexcept : BinaryOutputPin(id) {}

private:
    virtual std::expected<void, IoFailureReason> checkWritability() noexcept {
        return std::expected<void, IoFailureReason>();
    }
    virtual std::expected<void, IoFailureReason> doWrite(const bool value) noexcept {
        cyw43_arch_gpio_put(getPinId(), value);
        return std::expected<void, IoFailureReason>();
    }
} ;
#endif

#ifndef LED_DELAY_MS
#define LED_DELAY_MS 100
#endif

//TODO GPIO output set : 16, 17, 18
//TODO GPIO input : 21

// Perform initialisation
int pico_led_init(void) {
#if defined(PICO_DEFAULT_LED_PIN)
    // A device like Pico that uses a GPIO for the LED will define PICO_DEFAULT_LED_PIN
    // so we can use normal GPIO functionality to turn the led on and off
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    return PICO_OK;
#elif defined(CYW43_WL_GPIO_LED_PIN)
    // For Pico W devices we need to initialise the driver etc
    return cyw43_arch_init();
#endif
}

// temporary, until proper hardware abstraction is written
#define GPIO_IN_0 21
#define GPIO_OUT_GR0_0 16
#define GPIO_OUT_GR0_1 17
#define GPIO_OUT_GR0_2 18

int pico_input_init() {
    gpio_init(GPIO_IN_0);
    gpio_set_dir(GPIO_IN_0, GPIO_IN);
    return PICO_OK ;
}

int main() {
    int rc = pico_led_init();
    hard_assert(rc == PICO_OK);

    rc = pico_input_init();
    hard_assert(rc == PICO_OK);


    // REQUIRES: PICO_DEFAULT_LED_PIN or CYW43_WL_GPIO_LED_PIN
    // instantiate the onboard led pin --
    #if defined(PICO_DEFAULT_LED_PIN)
    std::unique_ptr<BinaryOutputPin> pin = std::make_unique<NativePicoBinaryOutputPin>((PICO_DEFAULT_LED_PIN));
    #elif defined(CYW43_WL_GPIO_LED_PIN)
    std::unique_ptr<BinaryOutputPin> pin = std::make_unique<Cyw43PicoBinaryOutputPin>((CYW43_WL_GPIO_LED_PIN));
    #else
    std::unique_ptr<BinaryOutputPin> pin = std::make_unique<DummyBinaryOutputPin>((0));
    #endif

    std::unique_ptr<NativePicoBinaryInputPin> button = std::make_unique<NativePicoBinaryInputPin>((GPIO_IN_0));

    // ==== hardware is ready ====

    AnimatedBool sequence = AnimatedBool::createAnimation('*', ".*.*......") ;
    while (true) {
        auto readResult = button->read();
        if (readResult) {
            bool butValue = readResult.value();
            if (butValue) {
                pin->write(sequence.run());
            } else {
                pin->write(!sequence.run());
            }
        }
        sleep_ms(LED_DELAY_MS);
    }
}
