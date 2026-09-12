class IMUPacket
{
  byte header1;
  byte header2;

  float qw;
  float qx;
  float qy;
  float qz;

  int crc;
}

IMUPacket packet = new IMUPacket();
