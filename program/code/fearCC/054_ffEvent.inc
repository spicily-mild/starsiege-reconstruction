// order 054 ffEvent (id 35), retail 0x4b3afb, 1231 B. "ffEvent" = the fast-forward fade of a playback (GUESS 0.3): a RecordTimeEvent 0x459 (mode 0 = set
// the game time, playerPacketStream_p.h) at startTime, a fade-out FadeEvent (mode 2, duration argv[2]) ending at it, a fade-in FadeEvent (mode 1,
// duration argv[4]) at endTime. Locals GUESSES (0.2). argv: 1 startTime, 2 fadeOutDuration, 3 endTime, 4 fadeInDuration.
// The events are built inline in retail (null-tested new, vtable stores, the type of each stored by an inline ctor). HEADER REQUEST (actionCoordinator.h,
// playerPacketStream_p.h): FadeEvent() { type = 0x45a; }, RecordTimeEvent() { type = 0x459; }; SimAddress::set(...) inline (retail stores the three
// dwords inline). The findObject(0x27c) result is a plain C cast in retail (no type descriptor test).
{
   PlayerPacketStreamClient *stream = (PlayerPacketStreamClient *) manager->findObject(0x27c);
   if (!stream)
   {
      con->printf("ffEvent: PlayerPacketStreamClient doesn't exist");
      break;
   }
   if (argc != 5)
   {
      con->printf("ffEvent startTime fadeOutDuration endTime fadeInDuration");
      break;
   }
   RecordTimeEvent *mark = new RecordTimeEvent;
   mark->type = 0x459;   // retail: stored AFTER the null-test join (RecordTimeEvent has no inline ctor); the header ctor must go (header request)
   mark->time = atof(argv[1]) + stream->recordStart;
   mark->address.set((SimObject *)stream);
   mark->mode = 0;
   float endTime = atof(argv[3]) + stream->recordStart;   // a float local in retail (slot [ebp-0x388], read again for the fade-in time)
   mark->stamp = endTime;
   manager->postEvent(mark);
   int target = ActionCoordinator::find(manager)->getFadeTarget();
   FadeEvent *out = new FadeEvent;
   out->fade.color = Point3F(0, 0, 0);
   out->fade.duration = atof(argv[2]);
   out->fade.mode = 2;
   out->time = mark->time - out->fade.duration;
   out->address.set(ActionCoordinatorId);
   out->target = target;
   manager->postEvent(out);
   FadeEvent *in = new FadeEvent;
   in->fade.color = Point3F(0, 0, 0);
   in->fade.duration = atof(argv[4]);
   in->fade.mode = 1;
   in->time = endTime;
   in->address.set(ActionCoordinatorId);
   in->target = target;
   manager->postEvent(in);
}
break;
