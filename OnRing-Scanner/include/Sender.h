#ifndef Sender_h
#define Sender_h

#include <esp_now.h>
#include <WiFi.h>
#include "esp_wifi.h"

template<typename MessageType>
class Sender {
    public:
        typedef void (*ReceiverCallback)(MessageType& message);

        bool begin();
        bool send(MessageType& message);
        void onReceive(ReceiverCallback callback);

    private:
        uint8_t broadcastAddress[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
        static ReceiverCallback userCallback;
        static void receiveCallback(const esp_now_recv_info_t* recv_info, const uint8_t* data, int len);
};

#include "Sender.cpp"
#endif
