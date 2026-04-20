#include <Arduino.h>
#include <XDigit7Segment_74HC595.h>

#define DIGIT_COUNT 4 /* config !!!*/
#define SDI_PIN  18
#define SCLK_PIN 19
#define LOAD_PIN 23

XDigit7Segment_74HC595<DIGIT_COUNT> seg(SDI_PIN, SCLK_PIN, LOAD_PIN);

void setup() {
    Serial.begin(115200);
    seg.begin();
    Serial.printf("%d-Digit 7-Segment 74HC595 Example\n", DIGIT_COUNT);
}

// @formatter:off
void loop() {
    // int test
    int i0 = 0;         seg.printInt(i0, true);   Serial.printf("int %d\n", i0); delay(1000);
    int i1 = 1;         seg.printInt(i1, true);   Serial.printf("int %d\n", i1); delay(1000);
    int i2 = 100;       seg.printInt(i2);   Serial.printf("int %d\n", i2); delay(1000);
    int i3 = -30;       seg.printInt(i3);   Serial.printf("int %d\n", i3); delay(1000);
    int i4 = -999;      seg.printInt(i4);   Serial.printf("int %d\n", i4); delay(1000);
    int i5 = -9999;     seg.printInt(i5);   /* show ERROR for 4 Digit */ Serial.printf("int %d\n", i5); delay(1000);
    int i6 = 99999;     seg.printInt(i6);   /* show ERROR for 4 Digit */ Serial.printf("int %d\n", i6); delay(1000);

    // float test
    float f0 = 0.0;     seg.printFloat(f0, 2, true);   Serial.printf("float %.2f\n", f0); delay(1000);
    float f1 = 1.9;     seg.printFloat(f1, 1, true);   Serial.printf("float %.1f\n", f1); delay(1000);
    float f2 = 10.3;    seg.printFloat(f2, 2);   Serial.printf("float %.2f\n", f2); delay(1000);
    float f3 = -30.7;   seg.printFloat(f3, 1);   Serial.printf("float %.1f\n", f3); delay(1000);
    float f4 = -9.688;  seg.printFloat(f4, 2);   Serial.printf("float %.2f\n", f4); delay(1000);
    float f5 = -99.68;  seg.printFloat(f5, 2);   /* show ERROR for 4 Digit */ Serial.printf("print float %.2f\n", f5); delay(1000);
    float f6 = 999.88;  seg.printFloat(f6, 2);   /* show ERROR for 4 Digit */ Serial.printf("print float %.2f\n", f6); delay(1000);

    // degree
    int c0 = 23;        seg.printStr(String(c0) + XDigit7Segment_74HC595<DIGIT_COUNT>::DEGREE_CHAR);                 Serial.printf("degree ℃ %d\n", c0); delay(1000);
    int c1 = -3;        seg.printStr(String(c1) + XDigit7Segment_74HC595<DIGIT_COUNT>::DEGREE_CHAR);                 Serial.printf("degree ℃ %d\n", c1); delay(1000);
    float c2 = 27.1;    seg.printStr(String(c2, 1) + XDigit7Segment_74HC595<DIGIT_COUNT>::DEGREE_CHAR);   Serial.printf("degree ℃ %.1f\n", c2); delay(1000);
    float c3 = -9.8;    seg.printStr(String(c3, 1) + XDigit7Segment_74HC595<DIGIT_COUNT>::DEGREE_CHAR);   Serial.printf("degree ℃ %.f\n", c3);  delay(1000);

    // string
    String s0 = "FACE";   seg.printStr(s0);    Serial.printf("string %s\n", s0.c_str()); delay(1000);
    String s1 = "CAFE";   seg.printStr(s1);    Serial.printf("string %s\n", s1.c_str()); delay(1000);
    String s2 = "LEAF";   seg.printStr(s2);    Serial.printf("string %s\n", s2.c_str()); delay(1000);

    // clear
    seg.clear(); Serial.println("clear");  delay(5000);
}
// @formatter:on