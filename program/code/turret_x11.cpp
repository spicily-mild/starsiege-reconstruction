// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443c74 wrapAngle (GUESS name 0.3), 84 B incl. its three constants). Called by 0x444dd8, 0x4455e0, 0x445a58 with a float.
// An angle is brought into -pi..pi by one subtraction/addition of 2*pi (the double pi constants at 0x443cb4/0x443cc0 and the float 2*pi at 0x443cbc follow the code).
float __stdcall turretWrapAngle(float a)
{
   if (a > 3.141592653589793)
      a -= 6.2831853f;
   else if (a < -3.141592653589793)
      a += 6.2831853f;
   return a;
}
