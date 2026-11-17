# Definition object layouts recovered from DatPlugin handlers

Offsets are written by the script-command handlers in `DatPlugin`'s console callback
(0x412A80). Field labels come from the column comments in the game's own dat*.cs
scripts, so they are data labels, not original C++ member names. Gaps are fields the
handlers do not write directly (set through helper calls, defaults, or at runtime).

## projectile data, shared by newBullet/newMissile/newEnergy/newBeam/newMine/newBomb (looked up by id via 0x4129F4)  (plugin pointer `[ret:sub_4129F4]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x004 | int32 | (computed) | newBullet, newEnergy, newMissile |
| 0x008 | int32 (stricmp) | Bitmap | newBeam |
| 0x044 | int32 | Impaact_Id, ImpactId, Shield_Impact_Id | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x048 | int32 | Shield_ImpactId, Terrain_Impact_ID | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x04c | int32 | TerrainImpactId, argv20, argv26, argv33, argv36 | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x05c | float | Accel | newMine, newMissile |
| 0x060 | float | StartVel, Veloc, Velocity | newBeam, newBullet, newEnergy, newMine, newMissile |
| 0x064 | float | TermVel | newBomb, newMine, newMissile |
| 0x068 | float | Pseudo_Mass, Psuedo_Mass | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x06c | float | (computed) (scaled), Range | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x070 | float | (computed) (scaled), Min_Range, argv20 | newBomb, newMine, newMissile |
| 0x074 | float | (computed) (scaled), Duration, TerrainImpactId, argv26 | newBullet, newEnergy, newMine |
| 0x080 | float | GlowRng, Glow_Range | newBullet, newEnergy, newMissile |
| 0x094 | float | Var% (scaled) | newBeam |
| 0x09c | float | Near_Width | newBeam |
| 0x0a0 | float | Far_Width | newBeam |
| 0x0f4 | float | Alpha_Impact_ID | newBeam |
| 0x0f8 | float | Beam_Length | newBeam |
| 0x0fc | int32 | (computed) | newBeam |
| 0x108 | int8 | (computed) | newBeam |
| 0x10c | float | Turn, Turn_Rate, Turn_Rate_1 | newBeam, newBomb, newMine, newMissile |
| 0x110 | float | Jitter, Turn_Rate2, argv20, argv26 | newBeam, newBomb, newMine, newMissile |
| 0x118 | float | Rate1_Timeout, argv20, argv26, argv36 | newBomb, newMine, newMissile |
| 0x120 | float | Damage | newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x124 | float | Proximity | newMine |
| 0x12c | float | (computed) (scaled), Arming_Delay, argv36 | newMine, newMissile |
| 0x130 | float | (computed) (scaled), argv36 | newBullet, newEnergy, newMine, newMissile |
| 0x136 | int8 | (computed) | newMissile |
| 0x138 | int8 | (computed) | newMissile |
| 0x13c | float | Cruise_Envelope | newMine, newMissile |
| 0x140 | float | Blast, Blast_R, Blast_Radius | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x144 | float | Concussion_% | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x148 | float | Elec_% | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x14c | float | Therm%, Therm_% | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x150 | float | Spec_% | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x154 | float | Passthru_Shield | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x158 | float | Passthru_Armor | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x15c | float | Effect_v_Shield | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |
| 0x160 | float | Effect_v_Armor | newBeam, newBomb, newBullet, newEnergy, newMine, newMissile |

## FlyerDefinition  (plugin pointer `[esi+0x20]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x010 | int32 | Identity_Tag | FlyerBase |
| 0x03c | float | offsetX | FlyerCpit |
| 0x040 | float | offsetY | FlyerCpit |
| 0x044 | float | offsetZ | FlyerCpit |
| 0x048 | float | sphOffstX | FlyerColl |
| 0x04c | float | sphOffstY | FlyerColl |
| 0x050 | float | sphOffstZ | FlyerColl |
| 0x058 | float | MaxMass | FlyerBase |
| 0x05c | float | Radar_Cross_Section | FlyerBase |
| 0x060 | float | Combat_Value | FlyerBase |
| 0x064 | int32 | Combat_Value | FlyerBase |
| 0x068 | float | Tech_Level | FlyerBase |
| 0x070 | float | maxPosAcc | FlyerPos |
| 0x07c | int32 | (computed) | FlyerPos |
| 0x1c8 | int32 | (computed) | FlyerExhaust |
| 0x1fc | int32 | argv1 | FlyerSound |
| 0x200 | int32 | argv2 | FlyerSound |
| 0x204 | int32 | argv3 | FlyerSound |
| 0x208 | int32 | argv4 | FlyerSound |
| 0x20c | float | sphereRad | FlyerColl |
| 0x210 | float | maxLiftVel | FlyerPos |
| 0x214 | float | maxFallVel | FlyerPos |
| 0x218 | float | maxFlyVel | FlyerPos |
| 0x21c | float | fastLean | FlyerPos |
| 0x220 | float | maxRotXVel (scaled) | FlyerRot |
| 0x224 | float | maxRotYVel (scaled) | FlyerRot |
| 0x228 | float | maxRotZVel (scaled) | FlyerRot |
| 0x22c | float | thrustMultiple | FlyerPos |
| 0x230 | float | maxLean | FlyerNav |
| 0x234 | float | maxBank | FlyerNav |
| 0x238 | float | taxiRange | FlyerNav |
| 0x23c | float | shortRange | FlyerNav |
| 0x240 | float | mediumRange | FlyerNav |

## TankDefinition (also used for drones)  (plugin pointer `[esi+0x1c]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x010 | int32 | Identity_Tag | TankBase, droneBase |
| 0x03c | float | offsetX | TankCpit |
| 0x040 | float | offsetY | TankCpit |
| 0x044 | float | offsetZ | TankCpit |
| 0x048 | float | sphOffstX | TankColl, droneColl |
| 0x04c | float | sphOffstY | TankColl, droneColl |
| 0x050 | float | sphOffstZ | TankColl, droneColl |
| 0x054 | float | sphereRad | TankColl, droneColl |
| 0x058 | float | Mass | TankBase, droneBase |
| 0x05c | float | MaxMass | TankBase, droneBase |
| 0x060 | float | Combat_Value | TankBase, droneBase |
| 0x064 | int32 | Tech_Level | TankBase, droneBase |
| 0x068 | float | RCS | TankBase, droneBase |
| 0x070 | float | maxPosAcc | TankPos, dronePos |
| 0x074 | float | (computed) | TankPos, dronePos |
| 0x078 | float | minPosVel | TankPos, dronePos |
| 0x07c | float | maxForPosVel | TankPos, dronePos |
| 0x080 | float | maxRevPosVel | TankPos, dronePos |
| 0x084 | float | minRotVel (scaled) | TankRot, droneRot |
| 0x088 | float | maxRVSlow (scaled) | TankRot, droneRot |
| 0x08c | float | maxRVFast (scaled) | TankRot, droneRot |
| 0x188 | float | maxRVTurret (scaled) | TankRot, droneRot |
| 0x18c | float | TreadAnim_Rot_Coeff | droneAnim, tankAnim |
| 0x190 | float | Tread_Anim_Pos_Coeff | droneAnim, tankAnim |
| 0x194 | float | (computed) (scaled) | TankPos, dronePos |
| 0x198 | float | (computed) (scaled) | TankPos, dronePos |
| 0x19c | float | argv1, no | droneSlide, tankSlide |
| 0x1a0 | int32 | engine_sound_tag | droneSound, tankSound |

## HercDefinition  (plugin pointer `[esi+0x18]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x010 | int32 | Identity_Tag | hercBase |
| 0x03c | float | offsetX | hercCpit |
| 0x040 | float | offsetY | hercCpit |
| 0x044 | float | offsetZ | hercCpit |
| 0x048 | float | sphOffstX | hercColl |
| 0x04c | float | sphOffstY | hercColl |
| 0x050 | float | sphOffstZ | hercColl |
| 0x054 | float | sphereRad | hercColl |
| 0x058 | float | Mass | hercBase |
| 0x05c | float | MaxMass | hercBase |
| 0x060 | float | Combat_Value | hercBase |
| 0x064 | int32 | Tech_Level | hercBase |
| 0x068 | float | RCS | hercBase |
| 0x070 | float | maxPosAcc | hercPos |
| 0x078 | float | minPosVel | hercPos |
| 0x07c | float | maxForPosVel | hercPos |
| 0x080 | float | maxRevPosVel | hercPos |
| 0x084 | float | minRotVel (scaled) | hercRot |
| 0x088 | float | maxRVSlow (scaled) | hercRot |
| 0x08c | float | maxRVFast (scaled) | hercRot |
| 0x188 | float | toStandVel | hercAnim |
| 0x18c | float | toRunVel | hercAnim |
| 0x190 | float | toFastRunVel | hercAnim |
| 0x194 | float | toFastTurnVel (scaled) | hercAnim |
| 0x19c | float | (computed) (scaled) | hercPos |
| 0x1a0 | float | (computed) (scaled) | hercPos |
| 0x1a4 | int32 | Special | hercFootprint |

## current weapon definition  (plugin pointer `[esi+0xc]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x000 | int32 (stricmp) | Trans_MuzzleShape | weaponMuzzle |
| 0x004 | int32 | Techlevel | weaponInfo2 |
| 0x008 | float | CombatValue | weaponInfo2 |
| 0x00c | float | Mass | weaponInfo2 |
| 0x090 | int32 | Description_Tag | newWeapon |
| 0x09c | int32 | ShortName_tag | weaponInfo1 |
| 0x0a0 | int32 | Longname_tag | weaponInfo1 |
| 0x0a8 | int32 | projectileId | weaponAmmo, weaponEnergy |
| 0x0d0 | float | Reload/anim_time | weaponGeneral |
| 0x119 | int8 (stricmp) | Trans_MuzzleShape | weaponMuzzle |
| 0x128 | float | FlashRange | weaponMuzzle |
| 0x12c | float | Lock_time | weaponGeneral |
| 0x130 | int32 | startAmmo | weaponAmmo |
| 0x134 | int32 | maxAmmo | weaponAmmo |
| 0x138 | int32 | roundsPerVolley | weaponAmmo |
| 0x13c | float | Charge_limit | weaponEnergy |
| 0x140 | float | Charge_rate | weaponEnergy |

## SensorDefinition (newSensor)  (plugin pointer `[esi+0x24]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x000 | float | base | sensorMode |
| 0x004 | float | range | sensorMode |
| 0x008 | float | shutdown | sensorMode |
| 0x00c | float | squat | sensorMode |
| 0x010 | float | stop | sensorMode |
| 0x014 | float | slow | sensorMode |
| 0x018 | float | fast | sensorMode |
| 0x01c | float | activ | sensorMode |
| 0x020 | float | camo | sensorMode |
| 0x024 | float | jam | sensorMode |
| 0x028 | float | shld | sensorMode |
| 0x02c | float | tjam | sensorMode |
| 0x0bc | float | Sweep_Time | newSensor |

## ArmorDefinition (built by 0x40ee0c)  (plugin pointer `[ret:sub_40EE0C]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newArmor |
| 0x0bc | float | Con_shrug | newArmor |
| 0x0c0 | float | Con_eff | newArmor |
| 0x0c8 | float | Elec_shrug | newArmor |
| 0x0cc | float | Elec_eff | newArmor |
| 0x0d4 | float | Thrm_shrug | newArmor |
| 0x0d8 | float | Thrm_eff | newArmor |
| 0x158 | int32 | (computed) | newArmor |
| 0x15c | float | RCS_MOD | newArmor |
| 0x160 | float | reAlloc_rate | newArmor |
| 0x164 | float | regen_rate | newArmor |

## salvage/stash entry  (plugin pointer `[esi+0x28]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x004 | int32 | argv1 | addComponentToStashSalvage |
| 0x008 | int32 | (computed) | addComponentToStashSalvage |
| 0x00c | int32 | (computed) | addComponentToStashSalvage |
| 0x014 | float | argv5 | addComponentToStashSalvage |
| 0x018 | float | argv6 | addComponentToStashSalvage |
| 0x01c | float | argv7 | addComponentToStashSalvage |
| 0x024 | int32 | (computed) | addComponentToStashSalvage |
| 0x028 | int32 | argv9 | addComponentToStashSalvage |

## MountableDefinition (current component)  (plugin pointer `[esi+0x3c]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x010 | int32 | Tech_Level, argv1 | armorInfo2, cloakInfo2, engineInfo2, mountInfo2, reactorInfo2, sensorInfo2, shieldInfo2 |
| 0x014 | float | Damage, argv6 | armorInfo2, cloakInfo2, engineInfo2, mountInfo2, reactorInfo2, sensorInfo2, shieldInfo2 |
| 0x018 | int32 | Tech_Level, argv1 | armorInfo2, cloakInfo2, engineInfo2, mountInfo2, reactorInfo2, sensorInfo2, shieldInfo2 |
| 0x020 | float | Combat_Value, argv3 | armorInfo2, cloakInfo2, engineInfo2, mountInfo2, reactorInfo2, sensorInfo2, shieldInfo2 |
| 0x024 | float | Density, Mass, argv4 | armorInfo2, cloakInfo2, engineInfo2, mountInfo2, reactorInfo2, sensorInfo2, shieldInfo2 |
| 0x028 | int32 | Description_Tag, Description_tag, argv7 | armorInfo1, cloakInfo1, engineInfo1, mountInfo1, reactorInfo1, sensorInfo1, shieldInfo1 |
| 0x0b0 | int32 | ShortName_tag, argv1 | armorInfo1, cloakInfo1, engineInfo1, mountInfo1, reactorInfo1, sensorInfo1, shieldInfo1 |
| 0x0b4 | int32 | LongName_tag, argv2 | armorInfo1, cloakInfo1, engineInfo1, mountInfo1, reactorInfo1, sensorInfo1, shieldInfo1 |

## ComputerDefinition (built by 0x40f828)  (plugin pointer `[ret:sub_40F828]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newComputer |
| 0x00c | int32 | (computed) | newComputer |
| 0x0bc | float | zoom | newComputer |
| 0x0c0 | float | scanRange | newComputer |
| 0x0c4 | int32 | (computed), Lead_Indicator | newComputer |
| 0x0c8 | float | targetLabels | newComputer |
| 0x0cc | float | targetClosest | newComputer |
| 0x0d0 | int32 | (computed), autoTarget | newComputer |

## ret:sub_44ABFC  (plugin pointer `[ret:sub_44ABFC]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | addComponentToStashSalvage, newMountable |
| 0x00c | int32 | (computed) | newMountable |
| 0x098 | int32 | Sound_Tag | newWeapon |
| 0x0a4 | int32 | (computed) | newWeapon |
| 0x0cc | float | Damage | newWeapon |
| 0x184 | int32 | (computed) | newDrone, newFlyer, newHerc, newTank |

## CloakDefinition (built by 0x411868)  (plugin pointer `[ret:sub_411868]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newCloak |
| 0x0bc | float | rating (scaled) | newCloak |
| 0x0c0 | float | dmg_amt_glitch | newCloak |
| 0x0c4 | float | glitch_coef | newCloak |
| 0x0c8 | float | dmg_amt_fail | newCloak |
| 0x0cc | float | fail_coef | newCloak |

## BoosterDefinition (built by 0x40f1f4)  (plugin pointer `[ret:sub_40F1F4]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newBooster |
| 0x00c | int32 | (computed) | newBooster |
| 0x0bc | float | boostRatio | newBooster |
| 0x0c0 | float | energyCapacity | newBooster |
| 0x0c4 | float | burnRate | newBooster |
| 0x0c8 | float | chargeRate | newBooster |

## ECMDefinition (built by 0x41034c)  (plugin pointer `[ret:sub_41034C]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newECM |
| 0x0bc | float | JammingDistance | newECM |
| 0x0c0 | float | JammingChance | newECM |
| 0x0c4 | float | ChargeRate | newECM |
| 0x0c8 | float | ECM_Rating | newECM |

## ThermalDiffuserDefinition (built by 0x4109d8)  (plugin pointer `[ret:sub_4109D8]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newThermal |
| 0x0bc | float | JammingDistance | newThermal |
| 0x0c0 | float | JammingChance | newThermal |
| 0x0c4 | float | ChargeRate | newThermal |
| 0x0c8 | float | Rating | newThermal |

## ShieldDefinition (built by 0x4698ac)  (plugin pointer `[ret:sub_4698AC]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newShield |
| 0x0bc | float | chargeLimit | newShield |
| 0x0c0 | float | chargeRate | newShield |
| 0x0c4 | float | decay_time | newShield |
| 0x0c8 | float | constant | newShield |

## CapacitorDefinition (built by 0x40fd48)  (plugin pointer `[ret:sub_40FD48]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newCapacitor |
| 0x00c | int32 | (computed) | newCapacitor |
| 0x0bc | float | capacity | newCapacitor |
| 0x0c0 | float | chargeRate | newCapacitor |
| 0x0c4 | float | selfDamage | newCapacitor |

## EngineDefinition (built by 0x411c9c)  (plugin pointer `[ret:sub_411C9C]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newEngine |
| 0x0bc | float | Vel_Rating | newEngine |
| 0x0c0 | float | Accel_Rating | newEngine |
| 0x0c4 | float | AccelMax_V | newEngine |

## ReactorDefinition (built by 0x551e64)  (plugin pointer `[ret:sub_551E64]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newReactor |
| 0x0bc | float | Output | newReactor |
| 0x0c0 | float | Battery | newReactor |

## RepairModDefinition (built by 0x410e08)  (plugin pointer `[ret:sub_410E08]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newRepair |
| 0x0bc | float | Repair_Rate | newRepair |
| 0x0c0 | float | Energy_Drain | newRepair |

## drone explosion data  (plugin pointer `[esi+0x40]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x111 | int8 | (computed) | droneExplosion |
| 0x114 | float | argv2 | droneExplosion |

## ret:sub_40F3CC  (plugin pointer `[ret:sub_40F3CC]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x1fc | int32 | (computed) | newFlyer |
| 0x208 | int32 | (computed) | newFlyer |

## current hard point  (plugin pointer `[esi+0x10]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x010 | float | argv1 | hardPointDamage |
| 0x058 | int32 | argv1 | hardPointSpecial |

## BatteryDefinition (built by 0x551f40)  (plugin pointer `[ret:sub_551F40]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newBattery |
| 0x0bc | float | Capacity | newBattery |

## ShieldModulatorDefinition (built by 0x4699c0)  (plugin pointer `[ret:sub_4699C0]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newModulator |
| 0x0bc | float | FocusBoost | newModulator |

## ShieldAmplifierDefinition (built by 0x469b18)  (plugin pointer `[ret:sub_469B18]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x008 | int32 | (computed) | newAmplifier |
| 0x0bc | float | multiplier | newAmplifier |

## ret:sub_46A078  (plugin pointer `[ret:sub_46A078]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x17c | int8 | (computed) | allowVehicle |

## ret:sub_41B948  (plugin pointer `[ret:sub_41B948]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x0b8 | int8 | (computed) | allowComponent |

## ret:sub_49BD78  (plugin pointer `[ret:sub_49BD78]`)

| offset | type | field (script column) | set by |
|---|---|---|---|
| 0x178 | int8 | (computed) | allowWeapon |
