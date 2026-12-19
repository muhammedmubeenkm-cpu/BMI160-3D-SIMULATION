#include "Config.h"
#include "Packet.h"
#include "MadgwickAHRS.h"

#include <Wire.h>
#include <DFRobot_BMI160.h>
//#include <MadgwickAHRS.h>

DFRobot_BMI160 bmi160;
IMUPacket packet;
Madgwick filter;

void sendPacket(float qw, float qx, float qy, float qz)
{
    packet.header1 = 0xAA;
    packet.header2 = 0x55;

    packet.qw = qw;
    packet.qx = qx;
    packet.qy = qy;
    packet.qz = qz;

    packet.crc = crc16(
        (uint8_t*)&packet,
        sizeof(IMUPacket) - sizeof(uint16_t)
    );

    Serial.write((uint8_t*)&packet, sizeof(IMUPacket));
}
// void set up start
void setup()
{
    Serial.begin(SERIAL_BAUD);

    Wire.begin();

    delay(100);

    if (bmi160.softReset() != BMI160_OK)
    {
        //Serial.println("BMI160 Reset Failed");

        while (1);
    }

    if (bmi160.I2cInit(0x69) != BMI160_OK)
    {
        //Serial.println("BMI160 Init Failed");

        while (1);
    }

    //Serial.println("BMI160 Ready!");

    // old filter start

 //   filter.begin(100);

    // old filter end

    packet.header1 = 0xAA;
    packet.header2 = 0x55;

    packet.qw = 1.0f;
    packet.qx = 0.0f;
    packet.qy = 0.0f;
    packet.qz = 0.0f;
    
    packet.crc = crc16(
    (uint8_t*)&packet,
    sizeof(IMUPacket) - sizeof(uint16_t)
);
 filter.begin(100.0f);

}

// viod setup ends

// void loop start
void loop()
{
    int16_t imu[6];

    if (bmi160.getAccelGyroData(imu) == BMI160_OK)
    {
        // ---------- Raw sensor values ----------
        float gx = imu[0];
        float gy = imu[1];
        float gz = imu[2];

        float ax = imu[3];
        float ay = imu[4];
        float az = imu[5];

        // ---------- Convert to physical units ----------
        // These are INITIAL values.
        // We'll adjust them after checking your BMI160 settings.
        gx /= 16.4f;      // deg/s (assuming ±2000 dps)
        gy /= 16.4f;
        gz /= 16.4f;

        ax /= 16384.0f;   // g (assuming ±2g)
        ay /= 16384.0f;
        az /= 16384.0f;

        // ---------- Update Madgwick ----------
        filter.updateIMU(gx, gy, gz, ax, ay, az);
        // for testing
        //Serial.print("Q: ");

        //Serial.print(filter.getQuatW(), 6);
        //Serial.print(" ");

        //Serial.print(filter.getQuatX(), 6);
        //Serial.print(" ");

        //Serial.print(filter.getQuatY(), 6);
        //Serial.print(" ");

        //Serial.println(filter.getQuatZ(), 6);
        // test end
        // ---------- Read quaternion ----------
        float qw = filter.getQuatW();
        float qx = filter.getQuatX();
        float qy = filter.getQuatY();
        float qz = filter.getQuatZ();

        // ---------- Send to Processing ----------
        sendPacket(qw, qx, qy, qz);
    }

    delay(10);
}
// void loop ends
