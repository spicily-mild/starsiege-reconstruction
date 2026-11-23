// 0x548614 (slot 8)
bool InputConfigDelegate::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
   case SimInputEventType:
      return onInputEvent((const SimInputEvent *) event);
   }
   return SimObject::processEvent(event);
}

