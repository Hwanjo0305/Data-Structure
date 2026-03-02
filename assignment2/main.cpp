#include "device.h"
#include "manager.h"

int main() {

    Manager deviceManager;

    // Adding devices
    try {
        deviceManager.add_device(new Watch(1, "Apple", 10000));
        deviceManager.add_device(new Phone(2, "Samsung", 128));
        deviceManager.add_device(new Ring(3, "Amazon", true));
        deviceManager.add_device(new Earbud(4, "Sony", true));

        // Attempt to add a duplicate device
        deviceManager.add_device(new Watch(1, "Apple", 10000));  // This should throw an exception
    }
    catch (const DuplicateDevice& e) {
        std::cout << e.what() << std::endl;
        e.print_device_info();  // Print the device info directly
    }

    // Print all devices
    std::cout << "All devices:" << std::endl;
    deviceManager.print_all_devices();

    // Adding devices and delete devices repetely
    deviceManager.delete_device(Phone(2, "Samsung", 108));
    std::cout << "\nAfter deletion:" << std::endl;
    deviceManager.print_all_devices();

    deviceManager.delete_device(Watch(1, "Apple", 100000));
    std::cout << "\nAfter deletion:" << std::endl;
    deviceManager.print_all_devices();

    deviceManager.add_device(new Watch(5, "Apple", 30000));
    std::cout << "\nAfter adding:" << std::endl;
    deviceManager.print_all_devices();

    deviceManager.add_device(new Ring(6, "Gucci", false));
    std::cout << "\nAfter adding:" << std::endl;
    deviceManager.print_all_devices();

    // Test the compare_device function 2 times.
    std::cout << "\nTesting compare_device function:" << std::endl;
    if (deviceManager.compare_device(1, Phone(2, "Samsung", 128))) {
        std::cout << "Device at index 1 matches the specified device." << std::endl;
    } else {
        std::cout << "Device at index 1 does not match the specified device." << std::endl;
    }

    // Test the compare_device function
    std::cout << "\nTesting compare_device function:" << std::endl;
    if (deviceManager.compare_device(3, Ring(6, "Gucci", false))) {
        std::cout << "Device at index 3 matches the specified device." << std::endl;
    } else {
        std::cout << "Device at index 3 does not match the specified device." << std::endl;
    }

    // Find a device
    Device* foundDevice = deviceManager.find_device(Watch(5, "Apple", 30000));
    if (foundDevice != nullptr) {
        std::cout << "\nFound device:" << std::endl;
        foundDevice->print_device();
    } else {
        std::cout << "\nDevice not found." << std::endl;
    }

    return 0;
}