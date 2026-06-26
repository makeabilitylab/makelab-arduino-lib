/**
 * @file Button.hpp
 * @brief Debounced digital button input with press/release detection.
 *
 * Provides a simple Button class that handles debouncing internally,
 * supports both active-low (with internal pull-up) and active-high wiring,
 * and exposes press, release, and state-change queries.
 *
 * There are lots of wonderful button classes for Arduino. For a relatively recent
 * breakdown, see this Stack Overflow post: https://arduino.stackexchange.com/a/80857/63793.
 * However, all of these libraries are external. Sometimes, I just want to rely on my own code
 * and import as few libraries as possible.
 *
 * A few well-designed libraries that I also took inspiration from:
 *  - https://github.com/avandalen/avdweb_Switch
 *  - https://github.com/evert-arias/EasyButton
 *  - https://github.com/JChristensen/JC_Button
 *
 * @section usage Usage Example
 * @code
 *   Button myButton(2);  // pin 2, 25ms debounce, internal pull-up, active-low
 *
 *   void setup() {
 *     myButton.begin();   // must call before read()
 *   }
 *
 *   void loop() {
 *     myButton.read();
 *     if (myButton.isPressed())      { }  // currently held down
 *     if (myButton.wasJustPressed()) { }  // just pressed (press edge)
 *     if (myButton.wasReleased())    { }  // just released (release edge)
 *   }
 * @endcode
 *
 * @author Jon E. Froehlich
 *
 * By Professor Jon E. Froehlich
 * Director, Makeability Lab: https://makeabilitylab.cs.washington.edu/
 * Physical Computing Textbook: https://makeabilitylab.github.io/physcomp/
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <Arduino.h>

class Button {
  protected:
    uint8_t _pin;                         ///< The digital input pin connected to the button
    bool _isInternalPullUpEnabled;        ///< If true, INPUT_PULLUP is used in begin()
    bool _isActiveLow;                    ///< If true, LOW means pressed (typical with pull-ups)
    bool _stateChange;                    ///< True if the state changed on the most recent read()
    bool _curState;                       ///< Current debounced state: true == pressed
    bool _prevState;                      ///< Previous debounced state
    unsigned long _lastReadTimestamp;     ///< millis() timestamp of the most recent read()
    unsigned long _lastChangeTimestamp;   ///< millis() timestamp of the last state change
    unsigned long _debounceTime;          ///< Debounce window in milliseconds

  public:
    /**
     * @brief Construct a new Button.
     *
     * @param buttonPin              Digital pin connected to the button
     * @param debounceTime           Debounce window in ms (default 25)
     * @param internalPullUpEnabled  Enable INPUT_PULLUP (default true)
     * @param activeLow              If true, LOW == pressed (default true)
     */
    Button(uint8_t buttonPin, unsigned long debounceTime = 25,
           bool internalPullUpEnabled = true, bool activeLow = true)
      // NOTE: members are initialized in declaration order (not the order
      // listed here), so this list is kept in declaration order to avoid a
      // -Wreorder warning.
      : _pin(buttonPin),
        _isInternalPullUpEnabled(internalPullUpEnabled),
        _isActiveLow(activeLow),
        _stateChange(false),
        _curState(false),
        _prevState(false),
        _lastReadTimestamp(0),
        _lastChangeTimestamp(0),
        _debounceTime(debounceTime)
    {}

    /**
     * @brief Initialize the button pin and read the initial state.
     *        You must call begin() before read() — typically in setup().
     */
    void begin() {
      pinMode(_pin, _isInternalPullUpEnabled ? INPUT_PULLUP : INPUT);

      unsigned long curTimestampMs = millis();
      _curState = (digitalRead(_pin) == HIGH);

      // If active low, invert the state so that _curState == true means "pressed"
      // (regardless of the wiring). This normalization makes all the query methods
      // (isPressed, wasPressed, etc.) work in terms of "pressed" vs "not pressed"
      // without the caller needing to think about LOW vs HIGH.
      if (_isActiveLow) {
        _curState = !_curState;
      }

      _lastReadTimestamp = curTimestampMs;
      _lastChangeTimestamp = curTimestampMs;
      _prevState = _curState;
      _stateChange = false;
    }

    /**
     * @brief Read the pin and update the debounced button state.
     *
     * Call this once per loop() iteration. After calling, use isPressed(),
     * wasJustPressed(), wasReleased(), and didStateChange() to query the result.
     *
     * Debouncing uses a "lockout" strategy: the first edge is accepted
     * immediately, then further changes are ignored for the debounce window.
     * This is responsive and works well for pushbuttons with INPUT_PULLUP; in
     * very noisy or long-wire setups, a "wait until the level is stable"
     * strategy would reject electrical spikes more aggressively.
     *
     * @return true if the button is currently pressed (after debouncing)
     */
    bool read() {
      unsigned long curTimestampMs = millis();
      bool pinVal = (digitalRead(_pin) == HIGH);

      if (_isActiveLow) {
        pinVal = !pinVal;
      }

      if (curTimestampMs - _lastChangeTimestamp < _debounceTime) {
        // Still within the debounce window — ignore any changes to avoid
        // registering spurious transitions from mechanical switch bounce
        _stateChange = false;
      } else {
        _prevState = _curState;
        _curState = pinVal;
        _stateChange = (_curState != _prevState);
        if (_stateChange) {
          _lastChangeTimestamp = curTimestampMs;
        }
      }

      _lastReadTimestamp = curTimestampMs;
      return _curState;
    }

    /**
     * @brief Returns true if button state is currently pressed. Does not call read().
     * @return true if the button is held down
     */
    bool isPressed() const {
      return _curState;
    }

    /**
     * @brief Returns true on the read() cycle when the button is released
     *        (a release "edge"). Does not call read().
     * @return true the first read() after the button goes from pressed to released
     */
    bool wasReleased() const {
      return _stateChange && !_curState;
    }

    /**
     * @brief Returns true on the read() cycle when the button is pressed
     *        (a press "edge"). Does not call read().
     * @return true the first read() after the button goes from released to pressed
     */
    bool wasJustPressed() const {
      return _stateChange && _curState;
    }

    /**
     * @brief Returns true the read() cycle immediately after the button is released.
     *        Does not call read().
     *
     * @deprecated Despite its name, this fires on RELEASE, not press. It is kept
     * for backwards compatibility; new code should use wasReleased() (identical
     * behavior, clearer name), or wasJustPressed() to detect the press edge.
     *
     * @return true on the read() cycle immediately after the button is released
     */
    bool wasPressed() const {
      return wasReleased();
    }

    /**
     * @brief Returns true if the button state changed between reads.
     * @return true if the state transitioned between pressed and released
     */
    bool didStateChange() const {
      return _stateChange;
    }

    /**
     * @brief Returns the time in milliseconds since the last button state changed.
     * @return Milliseconds since the last press or release transition
     */
    unsigned long timeSinceLastStateChange() const {
      return millis() - _lastChangeTimestamp;
    }

    /**
     * @brief The time in milliseconds (from millis()) of the last state change.
     * @return Timestamp in milliseconds
     */
    unsigned long lastStateChangeTimestamp() const {
      return _lastChangeTimestamp;
    }

    /**
     * @brief Returns the time in milliseconds since the most recent read().
     * @return Milliseconds since the last call to read() (or begin())
     */
    unsigned long timeSinceLastRead() const {
      return millis() - _lastReadTimestamp;
    }

    /**
     * @brief The time in milliseconds (from millis()) of the most recent read().
     * @return Timestamp in milliseconds of the last read() (or begin())
     */
    unsigned long lastReadTimestamp() const {
      return _lastReadTimestamp;
    }
};
