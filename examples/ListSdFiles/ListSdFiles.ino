/**
 * Counts and lists files on an SD card using FileUtils.
 *
 * Demonstrates:
 *  - FileUtils::countMatchingFiles() to count files by extension
 *  - FileUtils::printDirectory() to print a directory tree to Serial
 *
 * Requires:
 *  - Makeability Lab library (FileUtils.hpp)
 *  - The SD library (bundled with the Arduino IDE)
 *  - An SD card module wired over SPI; set SD_CS_PIN to your card's CS pin
 *
 * By Professor Jon E. Froehlich
 * Director, Makeability Lab: https://makeabilitylab.cs.washington.edu/
 * Physical Computing Textbook: https://makeabilitylab.github.io/physcomp/
 */
#include <SD.h>
#include <FileUtils.hpp>

const int SD_CS_PIN = 10;  // chip-select pin for your SD module

void setup() {
  Serial.begin(9600);
  while (!Serial) { ; }  // wait for Serial on boards that need it

  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("SD card initialization failed!");
    return;
  }

  int count = FileUtils::countMatchingFiles("/", ".txt");
  Serial.print("Number of .txt files in root: ");
  Serial.println(count);

  Serial.println("Full directory listing:");
  FileUtils::printDirectory("/");
}

void loop() {
}
