#pragma once

#include <Arduino.h>

template <uint8_t NUM_DIGITS>
class XDigit7Segment_74HC595 {
public:
    static const uint8_t SEG_DP = 0x80;
    static const char DEGREE_CHAR = '\x07';
    static const char NO_PADDING_CHAR = '\0';

    XDigit7Segment_74HC595(const int sdiPin, const int sclkPin, const int loadPin, bool commonAnode = true) {
        _sdiPin = sdiPin;
        _sclkPin = sclkPin;
        _loadPin = loadPin;
        _commonAnode = commonAnode;
    }

    void begin() {
        pinMode(_sclkPin, OUTPUT);
        pinMode(_loadPin, OUTPUT);
        pinMode(_sdiPin, OUTPUT);
        digitalWrite(_sclkPin, LOW);
        digitalWrite(_loadPin, LOW);
        digitalWrite(_sdiPin, LOW);
        clear();
    }

    void printInt(const int value, const bool zeroPad = false) {
        const auto s = String(value);
        if (value >= 0) {
            _printStr(s, zeroPad ? '0' : ' ');
        } else {
            _printStr(s, ' ');
        }
    }

    void printFloat(const float value, const int decimalPlaces, const bool zeroPad = false) {
        const auto s = String(value, decimalPlaces);
        if (value >= 0) {
            _printStr(s, zeroPad ? '0' : ' ');
        } else {
            _printStr(s, ' ');
        }
    }

    void printStr(const String& text) {
        _printStr(text, ' ');
    }

    void clear() {
        _clear(true);
    }

protected:
    int _sclkPin;
    int _loadPin;
    int _sdiPin;
    bool _commonAnode;

    uint8_t _buffer[NUM_DIGITS] = {};
    bool _dots[NUM_DIGITS] = {};

    void _clear(const bool flush = true) {
        for (int i = 0; i < NUM_DIGITS; i++) {
            _buffer[i] = _charToSegments(' ');
            _dots[i] = false;
        }
        if (flush) {
            _writeAll();
        }
    }

    void _shiftOut(const uint8_t data) const {
        for (int i = 7; i >= 0; i--) {
            digitalWrite(_sdiPin, (data >> i) & 0x01);
            digitalWrite(_sclkPin, LOW);
            digitalWrite(_sclkPin, HIGH);
        }
    }

    void _latch() const {
        digitalWrite(_loadPin, LOW);
        digitalWrite(_loadPin, HIGH);
    }

    void _writeAll() {
        for (int i = 0; i < NUM_DIGITS; i++) {
            uint8_t segment = _buffer[i];
            if (_dots[i]) {
                segment |= SEG_DP;
            } else {
                segment &= ~SEG_DP;
            }
            if (_commonAnode) {
                segment = ~segment;
            }
            _shiftOut(segment);
        }
        _latch();
    }

    void _printStr(const String& text, const char leftPadChar = NO_PADDING_CHAR) {
        // 清空buffer
        _clear(false);
        String printText = text;

        // 字符长度判断
        String calculateText = printText;
        calculateText.replace(".", "");
        const int calculateLength = calculateText.length();
        if (calculateLength > NUM_DIGITS) {
            const String errMsg = String("ERROR").substring(0, NUM_DIGITS);
            _printStr(errMsg, NO_PADDING_CHAR); // just one recursion
            return;
        }

        // 对齐全填充
        if (leftPadChar != NO_PADDING_CHAR && calculateLength < NUM_DIGITS) {
            for (int i = 0; i < NUM_DIGITS - calculateLength; ++i) {
                printText = String(leftPadChar) + printText;
            }
        }

        // 缓存填充
        int pos = 0;
        int i = printText.length() - 1;
        while (i >= 0 && pos < NUM_DIGITS) {
            const char ch = printText[i];
            if (ch == '.') {
                _dots[pos] = true;
                i--;
                continue;
            }

            _buffer[pos] = _charToSegments(ch);
            i--;
            pos++;
        }

        // 显示字符
        _writeAll();
    }

    static uint8_t _charToSegments(char ch) {
        const static uint8_t numMap[] = {
            // Index 0-9: digits '0'-'9'
            0x3F, // 0
            0x06, // 1
            0x5B, // 2
            0x4F, // 3
            0x66, // 4
            0x6D, // 5
            0x7D, // 6
            0x07, // 7
            0x7F, // 8
            0x6F, // 9
        };
        if (ch >= '0' && ch <= '9') {
            return numMap[ch - '0'];
        }
        switch (ch) {
            case 'A':
            case 'a':
                return 0x77;
            case 'B':
            case 'b':
                return 0x7C;
            case 'C':
                return 0x39;
            case 'c':
                return 0x58;
            case 'D':
            case 'd':
                return 0x5E;
            case 'E':
            case 'e':
                return 0x79;
            case 'F':
            case 'f':
                return 0x71;
            case 'G':
                return 0x3D;
            case 'g':
                return 0x6F;
            case 'H':
                return 0x76;
            case 'h':
                return 0x74;
            case 'I':
                return 0x06;
            case 'i':
                return 0x04;
            case 'J':
            case 'j':
                return 0x1E;
            case 'L':
            case 'l':
                return 0x38;
            case 'N':
                return 0x37;
            case 'n':
                return 0x54;
            case 'O':
                return 0x3F;
            case 'o':
                return 0x5C;
            case 'P':
            case 'p':
                return 0x73;
            case 'R':
                return 0x77;
            case 'r':
                return 0x50;
            case 'S':
            case 's':
                return 0x6D;
            case 'T':
            case 't':
                return 0x78;
            case 'U':
                return 0x3E;
            case 'u':
                return 0x1C;
            case 'Y':
            case 'y':
                return 0x6E;
            case ' ':
                return 0x00;
            case '-':
                return 0x40;
            case '_':
                return 0x08;
            case DEGREE_CHAR:
                return 0x63;
            default:
                return 0x00;
        }
    }
};