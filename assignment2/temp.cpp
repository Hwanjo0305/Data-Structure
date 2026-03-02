#include "device.h"

/* Write your code here */
using namespace std;


Device::Device(int id, const std::string& type, const std::string& brand) : device_id(id), device_type(type), brand(brand) {   
}


Device::~Device() {
}

bool Device::operator==(const Device& other) const {
    if((this->device_id == other.device_id) && (this->device_type == other.device_type) && (this->brand == other.brand)) {
        return true;
    } else {
        return false;
    }
}

bool Device::operator<(const Device& other) const {
    if(this->device_id < other.device_id) {
        delete this;
        delete &other;
        return true;
    } else {
        delete this;
        delete &other;
        return false;
    }
}

bool Device::operator>(const Device& other) const {
    if(this->device_id > other.device_id) {
        delete this;
        delete &other;
        return true;
    }
    else {
        delete this;
        delete &other;
        return false;
    }
}

bool Device::operator>=(const Device& other) const {
    if(this->device_id >= other.device_id) {
        delete this;
        delete &other;
        return true;
    } else {
        delete this;
        delete &other;
        return false;
    }
}

bool Device::operator<=(const Device& other) const {
    if(this->device_id <= other.device_id) {
        delete this;
        delete &other;
        return true;
    } else {
        delete this;
        delete &other;
        return false;
    }
}

Phone::Phone(int id, const std::string &brand, int data_usage) : Device(id,"Phone",brand),data_usage(data_usage) {
}

Phone::~Phone() {

}

void Phone::print_device() const {
    cout << "Phone[ID: " << device_id << ", Brand: " << device_type << ", Data Usage: " << data_usage << " GB]" << endl;
}

bool Phone::operator<(const Phone& other) const {
    if(this->data_usage < other.data_usage) {
        delete this;
        delete &other;
        return true;
    }
    else {
        delete this;
        delete &other;
        return false;
    }
}

bool Phone::operator>(const Phone& other) const {
    if(this->data_usage> other.data_usage) {
        delete this;
        delete &other;
        return true;
    } else {
        delete this;
        delete &other;
        return false;
    }
}

bool Phone::operator<=(const Phone& other) const {
    if(this->data_usage <= other.data_usage) {
        delete this;
        delete &other;
        return true;
    } else {
        delete this;
        delete &other;
        return false;
    }
}

bool Phone::operator>=(const Phone& other) const {
    if(this->data_usage >= other.data_usage) {
        delete this;
        delete &other;
        return true;
    } else {
        delete this;
        delete &other;
        return false;
    }
}

Watch::Watch(int id, const std::string& brand, int step_count) : Device(id,"Watch",brand), step_count(step_count) {    
}

Watch::~Watch() {

}

void Watch::print_device()const {
    cout << "Watch[ID: " << device_id << ", Brand: " << device_type << ", Step Count: " << step_count << "]" << endl;
}

bool Watch::operator<(const Watch& other) const {
    if(this->step_count < other.step_count) {
        delete this;
        delete &other;
        return true;
    } else {
        delete this;
        delete &other;
        return false;
    }
}

bool Watch::operator>(const Watch& other) const {
    if(this->step_count > other.step_count) {
        delete this;
        delete &other;
        return true;
    } else {
        delete this;
        delete &other;
        return false;
    }
}

bool Watch::operator>=(const Watch& other) const {
    if(this->step_count >= other.step_count) {
        delete this;
        delete &other;
        return true;;
    } else {
        delete this;
        delete &other;
        return false;
    }
}

bool Watch::operator<=(const Watch& other) const {
    if(this->step_count <= other.step_count) {
        delete this;
        delete &other;
        return true;
    } else {
        delete this;
        delete &other;
        return false;
    }
}

Ring::Ring(int id, const std::string& brand, bool sleep_tracking) : Device(id, "Ring", brand), sleep_tracking(sleep_tracking) {
}

Ring::~Ring() {

}

void Ring::print_device() const {
    if(sleep_tracking) {
        cout << "Ring[ID: " << device_id << ", Brand: " << device_type << ", Sleep Tracking : Enabled]" << endl;
    } else {
        cout << "Ring[ID: " << device_id << ", Brand: " << device_type << ", Sleep Tracking : Disabled]" << endl;
    }
}

Earbud::Earbud(int id, const std::string& brand, bool noise_cancel) : Device(id, "Earbud", brand), noise_cancellation(noise_cancel) {
}

Earbud::~Earbud() {
    
}

void Earbud::print_device() const {
    if(noise_cancellation) {
        cout << "Earbud[ID: " << device_id << ", Brand: " << device_type << ", Noise Cancellation : Enabled]" << endl;
    } else {
        cout << "Earbud[ID: " << device_id << ", Brand: " << device_type << ", Noises Cancellation : Disabled]" << endl;
    }
}