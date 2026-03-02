#include "manager.h"

/* Write your code here */

Manager::Manager() {
    device_count = 0;
}

void Manager::add_device(Device* device) {
    bool dup = false;
    for(int i = 0; i < device_count; i++) {
        if(*(this->devices[i]) == *device) { // compare device
            dup = true;
            throw DuplicateDevice(device);
        }
    }
    if(!dup) {
        devices[device_count] = device;
        device_count++;
    } else {
        delete &device;
    }
}

bool Manager::compare_device(int index, const Device& other) const {
    if(*devices[index] == other) 
        return true;
    else
        return false;
}

Device* Manager::find_device(const Device& search_device) const {
    bool found = false;
    Device* temp;
    for(int i = 0; i < device_count; i++) {
        if(*devices[i]==search_device) {
            found = true;
            temp = devices[i];
        }
    }
    if(found) 
        return temp;
    else
        return nullptr;
}

void Manager::delete_device(const Device& device) {
    int target = -1;
    for(int i = 0; i < device_count; i++) {
        if(*devices[i]==device)
            target = i;
    }
    delete devices[target];
    
    for(int j = target; j < device_count-1; j++) {
        devices[j] = devices[j+1];
    }
    devices[device_count-1] = nullptr;
    device_count--;
}

void Manager::print_all_devices() const {
    for(int i = 0; i < device_count; i++) {
        if(devices[i]!=nullptr)
            devices[i]->print_device();
    }
}

Manager::~Manager() {
    for(int i = 0; i < device_count; i++) {
        delete devices[i];
        devices[i] = nullptr;
    }
}