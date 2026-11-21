{
   if (isRemoved())
      return;
   if (disabled)
      return;
   if (hercSimpleMode)
   {
      if (isGhost())
      {
         if (flagBf1)
            sub_49eb08();
         else
            sub_49e6b4();
      }
      else
         sub_4a3534();
   }
   else
   {
      if (watchB.elapsed() > 7.0f)
      {
         watchB.restart();
         setMaskBits(0x1bdec);
      }
      type.set(0x40000, weapons && weaponsAny(weapons));
      type.set(0x30000, isMode0());
      if (SimGame::get()->getManager(SimGame::SERVER) == manager || isFlagged())
         if (timerStep(timer9c8, stepDelta) && controlType != 0x800)
            setMaskBits(0x40);
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         vehicleClientStep(this, stepDelta);
      if (isPlayable())
         sub_49c5b0();
      if (isGhost())
         vehicleGhostStep(this);
      if (isGhost() || (weapons && weapons->firedMask))
      {
         if (isFlagged())
            if (!isFlag10() && !flag2fd)
                  vehicleAimStep(this);
         updateAimVector();
         weaponsUpdate(weapons, &aimBlock, &xform, SimGame::get()->getManager(SimGame::SERVER) == manager && !isFlagged());
      }
      vehicleFinishStep(this, stepDelta);
   }
}