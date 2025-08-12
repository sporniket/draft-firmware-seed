// future source header cartridge

// Phase 1 : a blink style project
// Using direct gpio access

#include <array>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <memory>

#include "cmspk/animval.hpp"
#include "cmspk/iopins.hpp"
#include "pico/stdlib.h"

using cmspk::animval::AnimatedBool;
using cmspk::iopins::BinaryInputPin;
using cmspk::iopins::BinaryOutputPin;
using cmspk::iopins::IoDirection;
using cmspk::iopins::IoFailureReason;

class DummyBinaryOutputPin : public BinaryOutputPin {
  public:
    virtual ~DummyBinaryOutputPin() noexcept {}
    DummyBinaryOutputPin(uint8_t id) noexcept : BinaryOutputPin(id) {}

  private:
    virtual std::expected<void, IoFailureReason> checkWritability() noexcept { return std::expected<void, IoFailureReason>(); }
    virtual std::expected<void, IoFailureReason> doWrite(const bool value) noexcept { return std::expected<void, IoFailureReason>(); }
};

class NativePicoBinaryOutputPin : public BinaryOutputPin {
  public:
    virtual ~NativePicoBinaryOutputPin() noexcept {}
    NativePicoBinaryOutputPin(uint8_t id) noexcept : BinaryOutputPin(id) {}

  private:
    virtual std::expected<void, IoFailureReason> checkWritability() noexcept { return std::expected<void, IoFailureReason>(); }
    virtual std::expected<void, IoFailureReason> doWrite(const bool value) noexcept {
        gpio_put(getPinId(), value);
        return std::expected<void, IoFailureReason>();
    }
};

class NativePicoBinaryInputPin : public BinaryInputPin {
  public:
    virtual ~NativePicoBinaryInputPin() noexcept {}
    NativePicoBinaryInputPin(uint8_t id) noexcept : BinaryInputPin(id) {}

  private:
    virtual std::expected<void, IoFailureReason> checkReadability() noexcept { return std::expected<void, IoFailureReason>(); }

    virtual std::expected<bool, IoFailureReason> doRead() noexcept { return 0 != gpio_get(getPinId()); }
};

// hardware registers for pin group read/write
// uint32_t* const SIO_BASE = 0xd0000000 ;
uint32_t *const SIO_GPIO_IN = (uint32_t *)0xd0000004;
uint32_t *const SIO_GPIO_OUT_SET = (uint32_t *)0xd0000014;
uint32_t *const SIO_GPIO_OUT_CLEAR = (uint32_t *)0xd0000018;

template <size_t N>
class NativePicoInputPinGroup : public cmspk::iopins::InputPinGroup<N> {
  public:
    virtual ~NativePicoInputPinGroup() noexcept {}
    NativePicoInputPinGroup(std::array<uint8_t, N> ids) noexcept : cmspk::iopins::InputPinGroup<N>(ids) {}

  private:
    virtual std::expected<void, IoFailureReason> checkReadability() noexcept { return std::expected<void, IoFailureReason>(); }

    virtual std::expected<std::bitset<N>, IoFailureReason> doRead() noexcept {
        std::bitset<N> result;
        std::bitset<32> gpios(*SIO_GPIO_IN);
        for (size_t i = 0; i < N; i++) {
            result[i] = gpios[this->getPinIds()[i]];
        }
        return result;
    }
};

template <size_t N>
class NativePicoOutputPinGroup : public cmspk::iopins::OutputPinGroup<N> {
  public:
    virtual ~NativePicoOutputPinGroup() noexcept {}
    NativePicoOutputPinGroup(std::array<uint8_t, N> ids) noexcept : cmspk::iopins::OutputPinGroup<N>(ids) {}

  private:
    virtual std::expected<void, IoFailureReason> checkWritability() noexcept { return std::expected<void, IoFailureReason>(); }

    virtual std::expected<void, IoFailureReason> doWrite(std::bitset<N> value) noexcept {
        std::bitset<32> toClear;
        std::bitset<32> toSet;
        for (size_t i = 0; i < N; i++) {
            uint8_t pinId = this->getPinIds()[i];
            if (value[i]) {
                toSet[pinId] = 1;
            } else {
                toClear[pinId] = 1;
            }
        }
        *SIO_GPIO_OUT_CLEAR = toClear.to_ulong();
        *SIO_GPIO_OUT_SET = toSet.to_ulong();
        return std::expected<void, IoFailureReason>();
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
    virtual std::expected<void, IoFailureReason> checkWritability() noexcept { return std::expected<void, IoFailureReason>(); }
    virtual std::expected<void, IoFailureReason> doWrite(const bool value) noexcept {
        cyw43_arch_gpio_put(getPinId(), value);
        return std::expected<void, IoFailureReason>();
    }
};
#endif

#ifndef LED_DELAY_MS
#define LED_DELAY_MS 100
#endif

// TODO GPIO output set : 16, 17, 18
// TODO GPIO input : 21

// temporary, until proper hardware abstraction and preparation is written.
// -- button set : 15, 14, 16, 17, in that order.
#define GPIO_IN_0 15
#define GPIO_IN_1 14
#define GPIO_IN_2 16
#define GPIO_IN_3 17
// -- LED set : 18 to 21, in that order.
#define GPIO_OUT_0 18
#define GPIO_OUT_1 19
#define GPIO_OUT_2 20
#define GPIO_OUT_3 21

// Perform initialisation
int pico_led_init(void) {
    // the set of LEDs
    gpio_init(GPIO_OUT_0);
    gpio_set_dir(GPIO_OUT_0, GPIO_OUT);
    gpio_init(GPIO_OUT_1);
    gpio_set_dir(GPIO_OUT_1, GPIO_OUT);
    gpio_init(GPIO_OUT_2);
    gpio_set_dir(GPIO_OUT_2, GPIO_OUT);
    gpio_init(GPIO_OUT_3);
    gpio_set_dir(GPIO_OUT_3, GPIO_OUT);

#if defined(PICO_DEFAULT_LED_PIN)
    // A device like Pico that uses a GPIO for the LED will define
    // PICO_DEFAULT_LED_PIN so we can use normal GPIO functionality to turn the
    // led on and off
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    return PICO_OK;
#elif defined(CYW43_WL_GPIO_LED_PIN)
    // For Pico W devices we need to initialise the driver etc
    return cyw43_arch_init();
#endif
}

int pico_input_init() {
    gpio_init(GPIO_IN_0);
    gpio_set_dir(GPIO_IN_0, GPIO_IN);
    gpio_init(GPIO_IN_1);
    gpio_set_dir(GPIO_IN_1, GPIO_IN);
    gpio_init(GPIO_IN_2);
    gpio_set_dir(GPIO_IN_2, GPIO_IN);
    gpio_init(GPIO_IN_3);
    gpio_set_dir(GPIO_IN_3, GPIO_IN);
    return PICO_OK;
}

int main() {
    int rc = pico_led_init();
    hard_assert(rc == PICO_OK);

    rc = pico_input_init();
    hard_assert(rc == PICO_OK);

// REQUIRES: PICO_DEFAULT_LED_PIN or CYW43_WL_GPIO_LED_PIN
// instantiate the onboard led pin --
#if defined(PICO_DEFAULT_LED_PIN)
    std::unique_ptr<BinaryOutputPin> onboardLed = std::make_unique<NativePicoBinaryOutputPin>((PICO_DEFAULT_LED_PIN));
#elif defined(CYW43_WL_GPIO_LED_PIN)
    std::unique_ptr<BinaryOutputPin> onboardLed = std::make_unique<Cyw43PicoBinaryOutputPin>((CYW43_WL_GPIO_LED_PIN));
#else
    std::unique_ptr<BinaryOutputPin> onboardLed = std::make_unique<DummyBinaryOutputPin>((0));
#endif

    // set of buttons
    std::array<uint8_t, 4> gpioInGroupButtons = {GPIO_IN_0, GPIO_IN_1, GPIO_IN_2, GPIO_IN_3};
    std::unique_ptr<NativePicoInputPinGroup<4>> buttonGroup = std::make_unique<NativePicoInputPinGroup<4>>(gpioInGroupButtons);

    // set of leds
    std::array<uint8_t, 4> gpioOutGroupLeds = {GPIO_OUT_0, GPIO_OUT_1, GPIO_OUT_2, GPIO_OUT_3};
    std::unique_ptr<NativePicoOutputPinGroup<4>> ledGroup = std::make_unique<NativePicoOutputPinGroup<4>>(gpioOutGroupLeds);

    // ==== hardware is ready ====

    AnimatedBool sequence = AnimatedBool::createAnimation('*', ".*.*......");
    while (true) {
        // blinky
        onboardLed->write(sequence.run());

        // each led assigned to each button
        auto in = buttonGroup->read();
        if (in) {
            ledGroup->write(in.value());
        }

        sleep_ms(LED_DELAY_MS);
    }
}
