// Tells the ESP32 Arduino core that we confirm new firmware ourselves.
// Must live in a .cpp file: the IDE's auto-prototypes break extern "C" in .ino files.
extern "C" bool verifyRollbackLater() { return true; }