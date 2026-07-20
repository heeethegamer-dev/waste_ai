  #include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

BLEServer* pServer = NULL;
BLECharacteristic* pCharacteristic = NULL;
bool deviceConnected = false;

// these exact uuids match your javascript file so they can rizz each other up
#define SERVICE_UUID        "12345678-1234-5678-1234-56789abcdef0"
#define CHARACTERISTIC_UUID "abcdef01-1234-5678-1234-56789abcdef0"

// server callback matrix to track if the phone is connected
class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
      deviceConnected = true;
      Serial.println("phone connected with max aura! 🔥");
    }
    void onDisconnect(BLEServer* pServer) {
      deviceConnected = false;
      Serial.println("phone took an l. advertising again...");
      BLEDevice::startAdvertising();
    }
};

// characteristic callback to read the data beamed from google chrome
class MyCharacteristicCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      String rxValue = pCharacteristic->getValue().c_str();

      if (rxValue.length() > 0) {
        Serial.print("received signal: ");
        Serial.println(rxValue);
        
        if (rxValue == "W") {
          Serial.println("wet waste detected! moving servo to wet bin.");
          // put your servo or motor driver code here for wet waste
          
        } 
        else if (rxValue == "D") {
          Serial.println("dry waste detected! moving servo to dry bin.");
          // put your servo or motor driver code here for dry waste
          
        }
      }
    }
};

void setup() {
  Serial.begin(115200); // make sure your serial monitor matches this baud rate!
  
  // initialize the ble device with the exact name your js is scanning for
  BLEDevice::init("waste_ai_esp");
  
  // spawn the ble server
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());
  
  // create the ble service
  BLEService *pService = pServer->createService(SERVICE_UUID);
  
  // create a ble characteristic for receiving data
  pCharacteristic = pService->createCharacteristic(
                      CHARACTERISTIC_UUID,
                      BLECharacteristic::PROPERTY_WRITE
                    );
                    
  pCharacteristic->setCallbacks(new MyCharacteristicCallbacks());
  
  // start the service
  pService->start();
  
  // start advertising the gyatt so the phone can find it
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);  // helps with mobile chrome stability
  pAdvertising->setMinPreferred(0x12);
  BLEDevice::startAdvertising();
  
  Serial.println("esp32 server is mewing. waiting for phone to connect...");
}

void loop() {
  // ble handles the callback entirely in the background
  // you can let this loop stay empty or add sensor reads here
  delay(10);
}