// 0x5485f8 (slot 9): the screen asks for the highest input priority
bool InputConfigDelegate::processQuery(SimQuery *query)
{
   if (query->type == SimInputPriorityQueryType)
   {
      SimInputPriorityQuery *priority = (SimInputPriorityQuery *) query;
      priority->priority = 5000;
      return true;
   }
   return SimObject::processQuery(query);
}

