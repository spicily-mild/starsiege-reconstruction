// order 022 cycleCamera, retail 0x4b117e, 84 B
{
   PlayerPacketStreamClient *ppsc = (PlayerPacketStreamClient *)manager->findObject(0x27c);
   if (!ppsc)
   {
      con->printf("no playerPacketStreamClient, must not be in sim yet");
      break;
   }
   ppsc->setViewFlag(!viewFlagByte);
}
break;
