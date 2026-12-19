import processing.serial.*;

Serial myPort;

void setup()
{
  size(799, 600, P3D);

  println(Serial.list());

  // Change this after checking the Serial Monitor
  myPort = new Serial(this, "COM5", 115200);

  myPort.clear();
}

void draw()
{
  background(40);

  receivePacket();

  lights();

  translate(width/2, height/2);

  applyQuaternion(packet.qw, packet.qx, packet.qy, packet.qz);

  drawCube();
}
void applyQuaternion(float w, float x, float y, float z)
{
  applyMatrix(
    1 - 2*y*y - 2*z*z,
    2*x*y - 2*z*w,
    2*x*z + 2*y*w,
    0,

    2*x*y + 2*z*w,
    1 - 2*x*x - 2*z*z,
    2*y*z - 2*x*w,
    0,

    2*x*z - 2*y*w,
    2*y*z + 2*x*w,
    1 - 2*x*x - 2*y*y,
    0,

    0,
    0,
    0,
    1
  );
}
