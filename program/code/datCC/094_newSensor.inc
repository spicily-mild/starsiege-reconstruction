// written (dc06 2026-12-03), retail 0x4175b8, 110 B. newSensor(id, range): GUESS name of the +0xb4 field (0.3). 0x54df08 = find-or-create of a sensor
// definition (name GUESS findSensorDefinition 0.3; returns a 288 B SensorDefinition, no header: seen through a local view).
{
   struct SensorDefDC06 { int id; unsigned type; char pad08[0xb4 - 8]; float range; };   // STAND-IN view: +0xb4 range
   extern void *findSensorDefinition(int id);                     // STAND-IN decl (0x54df08)
   extern void setComponentDefinition(int id, void *rec, int unused);
   int n = atoi(argv[1]);
   this->curSensor = findSensorDefinition(n);
   ((SensorDefDC06 *)this->curSensor)->type = 0x200;
   ((SensorDefDC06 *)this->curSensor)->id = n;
   ((SensorDefDC06 *)this->curSensor)->range = atof(argv[2]);
   setComponentDefinition(n, this->curSensor, *(int *)((char *)this + 4));
   this->curMountable = this->curSensor;
}
break;
