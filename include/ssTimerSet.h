// Reconstruction (retail 1.000), Starsiege-only: SSTimerSet and its three nested timer sets.
// File name ssTimerSet.h / ssTimerSet.cpp and every name here are GUESSES (confidence 0.5): retail's RTTI names SSTimerSet,
// SSTimerSet::FullSet, SSTimerSet::DoubleSet and SSTimerSet::FixedSet (a Starsiege copy of Tribes SimTimerSet, simTimerGrp.h).
// Layout from retail 1.000 (sizes from RTTI: SSTimerSet 128, each nested set 100; ctor 0x461748, getSet 0x4617bc):
//   SSTimerSet : SimSet   +0x60 SimTime timerInterval   +0x64 FullSet*   +0x68 DoubleSet*   +0x6c FixedSet*
//                         +0x70/+0x74 (include, exclude) mask pair of the full set; +0x78/+0x7c the pair of the double set
//   FullSet / DoubleSet / FixedSet : SimSet   +0x60 SimTime timerInterval (copied from the owner when the set is created)
// getSet(mask) picks the set by the object's type mask (SimObject +0x48): full set when (mask & 0x70) && !(mask & 0x74); else double set when
// (mask & 0x78) && !(mask & 0x7c); else the fixed set (the sets are created on first use).
#ifndef _SSTIMERSET_H_
#define _SSTIMERSET_H_

#include <simbase.h>
#include <simev.h>

class SSTimerSet : public SimSet
{
   typedef SimSet Parent;

   // fires the timer event each interval, catching up when the manager's target time is further ahead
   class FullSet : public SimSet
   {
      typedef SimSet Parent;
   public:
      SimTime timerInterval;
      FullSet(SimTime interval) { timerInterval = interval; }
      bool onAdd();
      bool processEvent(const SimEvent *);
   };
   // fires each interval, or every second interval (reporting twice the interval) when it would pass the target time
   class DoubleSet : public SimSet
   {
      typedef SimSet Parent;
   public:
      SimTime timerInterval;
      DoubleSet(SimTime interval) { timerInterval = interval; }
      bool onAdd();
      bool processEvent(const SimEvent *);
   };
   // fires exactly once per interval
   class FixedSet : public SimSet
   {
      typedef SimSet Parent;
   public:
      SimTime timerInterval;
      FixedSet(SimTime interval) { timerInterval = interval; }
      bool onAdd();
      bool processEvent(const SimEvent *);
   };

   SimTime  timerInterval;
   FullSet   *fullSet;
   DoubleSet *doubleSet;
   FixedSet  *fixedSet;
   UInt32 fullInclude, fullExclude;
   UInt32 doubleInclude, doubleExclude;

   SimSet *getSet(UInt32 mask);  // 0x4617bc

public:
   SSTimerSet(SimObjectId id, int unused, SimTime interval);
   void setFullMasks(UInt32 include, UInt32 exclude);
   void setDoubleMasks(UInt32 include, UInt32 exclude);
   void onDeleteNotify(SimObject *object);
   SimObject *addObject(SimObject *);
   void removeObject(SimObject *);
   bool onAdd();
};

#endif
