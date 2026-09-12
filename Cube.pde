void receivePacket()
{
  while (myPort.available() >= 20)
  {
    if ((myPort.read() & 0xFF) != 0xAA)
      continue;

    if ((myPort.read() & 0xFF) != 0x55)
      continue;

    byte[] data = new byte[16];

    myPort.readBytes(data);

    packet.qw = bytesToFloat(data, 0);
    packet.qx = bytesToFloat(data, 4);
    packet.qy = bytesToFloat(data, 8);
    packet.qz = bytesToFloat(data, 12);
    println(packet.qw, packet.qx, packet.qy, packet.qz);

    // Read CRC (not checked yet)
    myPort.read();
    myPort.read();
  }
}
float bytesToFloat(byte[] b, int index)
{
  int bits =
    (b[index] & 0xFF) |
    ((b[index+1] & 0xFF) << 8) |
    ((b[index+2] & 0xFF) << 16) |
    ((b[index+3] & 0xFF) << 24);

  return Float.intBitsToFloat(bits);
}
void drawCube()
{
  stroke(255);

  beginShape(QUADS);

  // Front (Red)
  fill(255,0,0);
  vertex(-50,-50,50);
  vertex(50,-50,50);
  vertex(50,50,50);
  vertex(-50,50,50);

  // Back (Green)
  fill(0,255,0);
  vertex(-50,-50,-50);
  vertex(-50,50,-50);
  vertex(50,50,-50);
  vertex(50,-50,-50);

  // Left (Blue)
  fill(0,0,255);
  vertex(-50,-50,-50);
  vertex(-50,-50,50);
  vertex(-50,50,50);
  vertex(-50,50,-50);

  // Right (Yellow)
  fill(255,255,0);
  vertex(50,-50,-50);
  vertex(50,50,-50);
  vertex(50,50,50);
  vertex(50,-50,50);

  // Top (Cyan)
  fill(0,255,255);
  vertex(-50,-50,-50);
  vertex(50,-50,-50);
  vertex(50,-50,50);
  vertex(-50,-50,50);

  // Bottom (Magenta)
  fill(255,0,255);
  vertex(-50,50,-50);
  vertex(-50,50,50);
  vertex(50,50,50);
  vertex(50,50,-50);

  endShape();
}
