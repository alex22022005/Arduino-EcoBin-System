#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN); // Create MFRC522 instance
Servo servoBio;                // Servo for bio waste
Servo servoNonBio;             // Servo for non-bio waste

void setup() {
  Serial.begin(9600);   // Initialize serial communication
  SPI.begin();          // Init SPI bus
  rfid.PCD_Init();      // Init MFRC522 card

  servoBio.attach(3);       // Attach bio waste servo to pin 3
  servoNonBio.attach(5);    // Attach non-bio waste servo to pin 5

  servoBio.write(0);        // Close bio waste bin initially
  servoNonBio.write(0);     // Close non-bio waste bin initially
}

void loop() {
  // Look for new cards
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    // Print UID of card
    Serial.print("UID tag :");
    String content = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
      Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
      Serial.print(rfid.uid.uidByte[i], HEX);
      content.concat(String(rfid.uid.uidByte[i] < 0x10 ? " 0" : " "));
      content.concat(String(rfid.uid.uidByte[i], HEX));
    }
    Serial.println();
    Serial.print("Message : ");
    content.toUpperCase();
    // If the card is authorized, open the respective bin
    if (content.substring(1) == "1A 2B 3C 4D") { // Change this UID to match your card's UID
      Serial.println("Authorized access");
      servoBio.write(90);    // Open bio waste bin
      delay(1000);           // Wait for 1 second
      servoBio.write(0);     // Close bio waste bin
    } else if (content.substring(1) == "5E 6F 7G 8H") { // Change this UID to match your card's UID
      Serial.println("Authorized access");
      servoNonBio.write(90); // Open non-bio waste bin
      delay(1000);           // Wait for 1 second
      servoNonBio.write(0);  // Close non-bio waste bin
    } else {
      Serial.println("Access denied");
    }
  }
  rfid.PICC_HaltA(); // Stop reading
  rfid.PCD_StopCrypto1(); // Stop encryption
}