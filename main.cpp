/*
Programme name:  stereo_receiver.cpp
Author: Judith Nnaji
Date:11/8/2025
Purpose: The programe demonstrates how to use classes, objects, mutator and accessor methods, and exception handling in C++. 
The program features a Stereo Receiver class that represents a real-life stereo system, including details like manufacturer, model, wattage, channel count, volume, band, frequency, equalizer settings, and Bluetooth support.
*/

#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <algorithm>

using namespace std;

class StereoReceiver {
private:
    // Attributes
    string manufacturer;
    string model;
    string serialNumber;
    int wattage;
    int numChannels;
    string band;
    double frequency;
    int volume;
    bool power;
    string equalizerMode;
    bool bluetoothEnabled;

public:
    // Constructor with comprehensive validation
    StereoReceiver(string man, string mod, string sn, int watt, int channels) {
        if (man.empty() || mod.empty() || sn.empty()) {
            throw invalid_argument("Manufacturer, Model, or Serial Number not provided.");
        }
        if (watt <= 0 || watt > 2000) {
            throw invalid_argument("Invalid Value – Wattage must be between 1-2000 watts.");
        }
        if (channels <= 0 || channels > 12) {
            throw invalid_argument("Invalid Value – Number of Channels must be between 1-12.");
        }

        manufacturer = man;
        model = mod;
        serialNumber = sn;
        wattage = watt;
        numChannels = channels;

        // Default settings
        power = false;
        volume = 5;
        band = "FM";
        frequency = 88.1;
        equalizerMode = "Flat";
        bluetoothEnabled = false;
    }

    // Accessor methods
    string getManufacturer() const { return manufacturer; }
    string getModel() const { return model; }
    string getSerialNumber() const { return serialNumber; }
    int getWattage() const { return wattage; }
    int getNumChannels() const { return numChannels; }
    string getBand() const { return band; }
    double getFrequency() const { return frequency; }
    int getVolume() const { return volume; }
    bool getPower() const { return power; }
    string getEqualizerMode() const { return equalizerMode; }
    bool getBluetoothEnabled() const { return bluetoothEnabled; }

    // Mutators with validation and exceptions
    void setPower(bool p) {
        power = p;
        cout << "Power turned " << (p ? "ON" : "OFF") << endl;
    }

    void setVolume(int vol) {
        if (vol < 0 || vol > 10) {
            throw invalid_argument("Invalid Value – Volume must be between 0 and 10.");
        }
        volume = vol;
        cout << "Volume set to: " << volume << endl;
    }

    void setBand(const string& b) {
        if (b != "AM" && b != "FM") {
            throw invalid_argument("Invalid Value – Band must be 'AM' or 'FM'.");
        }
        band = b;
        cout << "Band set to: " << band << endl;
    }

    void setFrequency(double freq) {
        // Use current band for validation
        if (band == "AM") {
            if (freq < 530.0 || freq > 1700.0)
                throw invalid_argument("Invalid Frequency – AM range is 530–1700 kHz.");
        }
        else if (band == "FM") {
            if (freq < 88.0 || freq > 108.0)
                throw invalid_argument("Invalid Frequency – FM range is 88.0–108.0 MHz.");
        }
        frequency = freq;
        cout << "Frequency set to: " << fixed << setprecision(1) << frequency
            << (band == "AM" ? " kHz" : " MHz") << endl;
    }

    void setEqualizerMode(const string& eq) {
        string validModes[] = { "rock", "jazz", "classical", "pop", "flat" };
        string lowerEq = eq;
        transform(lowerEq.begin(), lowerEq.end(), lowerEq.begin(), ::tolower);

        bool valid = false;
        for (int i = 0; i < 5; i++) {
            if (lowerEq == validModes[i]) {
                valid = true;
                lowerEq[0] = toupper(lowerEq[0]);
                equalizerMode = lowerEq;
                cout << "Equalizer set to: " << equalizerMode << " mode" << endl;
                break;
            }
        }
        if (!valid) {
            throw invalid_argument("Invalid Value – Equalizer must be Rock, Jazz, Classical, Pop, or Flat.");
        }
    }

    void setBluetoothEnabled(bool bt) {
        bluetoothEnabled = bt;
        cout << "Bluetooth " << (bt ? "enabled" : "disabled") << endl;
    }

    // Display current settings
    void display() const {
        cout << fixed << setprecision(1);
        cout << "\n=== Current Receiver Settings ===" << endl;
        cout << "Manufacturer: " << manufacturer << endl;
        cout << "Model: " << model << endl;
        cout << "Serial Number: " << serialNumber << endl;
        cout << "Wattage: " << wattage << "W" << endl;
        cout << "Channels: " << numChannels << endl;
        cout << "Power: " << (power ? "ON" : "OFF") << endl;
        cout << "Band: " << band << endl;
        cout << "Frequency: " << frequency << (band == "AM" ? " kHz" : " MHz") << endl;
        cout << "Volume: " << volume << endl;
        cout << "Equalizer Mode: " << equalizerMode << endl;
        cout << "Bluetooth: " << (bluetoothEnabled ? "Enabled" : "Disabled") << endl;
        cout << "================================" << endl;
    }
};

// --- Improved Helper Functions for Input ---
string getStringInput(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        if (!input.empty()) {
            return input;
        }
        cout << "Error: This field cannot be empty. Please try again.\n";
    }
}

int getIntInput(const string& prompt, int min = 1, int max = 2000) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number.\n";
        }
        else if (value < min || value > max) {
            cout << "Error: Value must be between " << min << " and " << max << ".\n";
        }
        else {
            cin.ignore(10000, '\n');
            return value;
        }
    }
}

double getDoubleInput(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number.\n";
        }
        else {
            cin.ignore(10000, '\n');
            return value;
        }
    }
}

string getBandInput() {
    string band;
    while (true) {
        cout << "Enter band (AM/FM): ";
        getline(cin, band);
        if (band == "AM" || band == "FM") {
            return band;
        }
        cout << "Error: Band must be 'AM' or 'FM'. Please try again.\n";
    }
}


int main() {
    cout << "=== Stereo Receiver Control System ===\n\n";

    StereoReceiver receiver("Default", "Default", "Default", 100, 2); // Default values that won't throw
    bool created = false;

    // Create receiver with try-catch
    while (!created) {
        try {
            string manufacturer = getStringInput("Enter manufacturer: ");
            string model = getStringInput("Enter model: ");
            string serial = getStringInput("Enter serial number: ");
            int watt = getIntInput("Enter wattage (1-2000): ", 1, 2000);
            int channels = getIntInput("Enter number of channels (1-12): ", 1, 12);

            receiver = StereoReceiver(manufacturer, model, serial, watt, channels);
            created = true;
            cout << "\n? Receiver created successfully!\n";
        }
        catch (const invalid_argument& e) {
            cout << "Error: " << e.what() << "\nPlease try again.\n\n";
        }
    }

    // Turn on the receiver
    receiver.setPower(true);

    // Modify settings with individual try-catch for each operation

    // Change band
    bool bandUpdated = false;
    while (!bandUpdated) {
        try {
            string band = getBandInput();
            receiver.setBand(band);
            bandUpdated = true;
        }
        catch (const invalid_argument& e) {
            cout << "Error setting band: " << e.what() << endl;
        }
    }

    // Change frequency 
    bool freqUpdated = false;
    while (!freqUpdated) {
        try {
            double freq = getDoubleInput("Enter frequency: ");
            receiver.setFrequency(freq);
            freqUpdated = true;
        }
        catch (const invalid_argument& e) {
            cout << "Error setting frequency: " << e.what() << endl;
            cout << "Please try again.\n";
        }
    }

    // Change volume
    bool volumeUpdated = false;
    while (!volumeUpdated) {
        try {
            int vol = getIntInput("Enter volume (0-10): ", 0, 10);
            receiver.setVolume(vol);
            volumeUpdated = true;
        }
        catch (const invalid_argument& e) {
            cout << "Error setting volume: " << e.what() << endl;
            cout << "Please try again.\n";
        }
    }

    // Change equalizer mode
    bool equalizerUpdated = false;
    while (!equalizerUpdated) {
        try {
            string eq = getStringInput("Enter equalizer mode (Rock/Jazz/Classical/Pop/Flat): ");
            receiver.setEqualizerMode(eq);
            equalizerUpdated = true;
        }
        catch (const invalid_argument& e) {
            cout << "Error setting equalizer: " << e.what() << endl;
            cout << "Please try again.\n";
        }
    }

    char bt;
    cout << "Enable Bluetooth? (y/n): ";
    cin >> bt;
    cin.ignore(10000, '\n');
    receiver.setBluetoothEnabled(bt == 'y' || bt == 'Y');

    // Display final settings
    receiver.display();

    // Turn off receiver
    receiver.setPower(false);

    cout << "\nProgram ended successfully.\n";
    return 0;

}
