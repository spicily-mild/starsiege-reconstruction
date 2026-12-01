// Reconstruction (partial file p1 of hudMeterCheckBox.cpp, retail 1.000 0x50ba94-0x50bab4: HudMeterCheckBox::setMeterType). See hudMeterCheckBox.cpp for the bounds and evidence. onAction 0x50bab4 and onRender 0x50bb84 are not exact yet (register differences, see the report); the constructor 0x50ba2c is outside this run's limits.
#include "hudMeterCheckBox_p.h"

namespace SimGui
{

// 0x50ba94 (GUESS 0.3)
void HudMeterCheckBox::setMeterType(Int32 type)
{
   meterType = type;
   titleTag = hudMeterTable[meterType].resTag;
}

}
