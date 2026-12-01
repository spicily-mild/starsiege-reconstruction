// Reconstruction (retail 1.000, Starsiege-only): the 1999 file holding CDAudio (the game's CD music player, a Redbook subclass; object id 0x28a of the
// manager, console commands cdAudioNew/Cycle/Stop/FadeStop) and ShellMusic (the looping shell music, a SimObject; sound id 0x708cb). No Tribes file
// (tribes_relatives: none; Redbook is Tribes' SimObjects/redbook.h). All member and function names are GUESSES, see cdAudio_p.h.
//
// FILE BOUNDS (evidence). Start 0x55a65c: the CDAudio constructor, first user of the vtable 0x6e9170, right after ssircClient.cpp's type descriptors
// (ssircClient.cpp comment). End 0x55b1fc: base.cpp (0x55b1fc, swapped) follows; the last functions here are the communal Persistent::TaggedClass<ShellMusic>
// members (create 0x55b194, dump 0x55b1b0, initPersistFields 0x55b1cc, deleting destructor 0x55b1d4) that the static `t` pulls in. Data 0x6e9008-0x6e9174.
// Order of the 1999 source (retail order): CDAudio members, getRedbookObj, focusChanged (function-local statics savedIndex 0x6e9008 + savedPlaylist 0x74ef54,
// guard 0x6e900c), ShellMusic (getClass 0x55abbc, constructor, onAdd, the free functions, processEvent), the static initialiser 0x55b03c (t, 0x6e9014) and its
// destructor 0x55b084 (also destroys savedPlaylist), the type descriptors 0x55b0ac-0x55b100, the destructor 0x55b100 and the TaggedClass communals.
#include "cdAudio_p.h"
#include "gwMain.h"
#include "grdBlock.h"          // for their literals only (C38): retail order ".sae" ".dtb" ".dtf"
#include "grdFile.h"

namespace Sfx { float convertFromLinear(float vol); }   // 0x5afa68 (soundFX.cpp)

// 0x55a65c
CDAudio::CDAudio()
{
   nextIndex = 0;
   fading = false;
   id = 0x28a;
   stopped = 1;
}

// 0x55a69c: command 0. Keeps the tracks that exist on the disc (2 .. track count; track 1 is the data track), stops a running one, then starts the first
void CDAudio::playTracks(int count, const UInt32 *tracks)
{
   if (isPlaying() && !isFadingOut())
      beginFadeOut();
   playlist.clear();
   nextIndex = 0;
   UInt32 trackCount = getTrackCount();
   for (int i = 0; i < count; i++)
      if (tracks[i] >= 2 && tracks[i] <= trackCount)
         playlist.push_back(tracks[i]);
   if (!isFadingOut())
   {
      if (isPlaying())
      {
         stopped = 1;
         adjustVolume(desiredVolume);
         Redbook::stop();
      }
      else if (playlist.size())
         playNext();
   }
}

// 0x55a79c slot 28: a track ended
void CDAudio::onPlayStopped()
{
   fading = false;
   adjustVolume(desiredVolume);
   playNext();
}

// 0x55a7bc: command 3
void CDAudio::clearPlaylist()
{
   playlist.clear();
   nextIndex = 0;
   stopped = 1;
}

// 0x55a7d4: command 2
void CDAudio::stopFaded()
{
   playlist.clear();
   nextIndex = 0;
   stopped = 1;
   if (volumeInitialized)
      beginFadeOut();
   else
   {
      fading = false;
      Redbook::stop();
   }
}

// 0x55a808 slot 25 (command 1)
void CDAudio::stop()
{
   stopped = 1;
   playlist.clear();
   nextIndex = 0;
   fading = false;
   adjustVolume(desiredVolume);
   Redbook::stop();
}

// 0x55a83c: starts the fade-out; processEvent steps it every 0.1 s
void CDAudio::beginFadeOut()
{
   if (volumeInitialized)
   {
      fading = true;
      SimMessageEvent::post(this, manager->getCurrentTime() + 0.1f, 0);
   }
}

// 0x55a8d0
void CDAudio::stopNow()
{
   fading = false;
   adjustVolume(desiredVolume);
   Redbook::stop();
}

// 0x55a8f0
bool CDAudio::isFadingOut()
{
   return fading;
}

// 0x55a8f8: plays the next playlist entry (wrapping round)
void CDAudio::playNext()
{
   if (playlist.size())
   {
      play(playlist[nextIndex]);
      stopped = 0;
      nextIndex++;
      if (nextIndex >= playlist.size())
         nextIndex = 0;
   }
}

// 0x55a930 slot 8: the fade-out step (message event 0x401) and the mixer notify
bool CDAudio::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimMessageEventType:
      {
         if (!fading)
            return true;
         float vol = getVolume();
         vol = 0.05f + vol;
         if (vol >= 1.0f)
            stopNow();
         else
         {
            adjustVolume(vol);
            SimMessageEvent::post(this, manager->getCurrentTime() + 0.1f, 0);
         }
         return true;
      }
      case SimMIXNotifyEventType:
         if (!fading)
            desiredVolume = getVolume();
         return true;
   }
   return Redbook::processEvent(event);
}

// 0x55aa48: the CDAudio object, the first member of the client manager's Redbook set (id 0x2f, SimRedbookSetId: Redbook::onAdd adds every Redbook to it)
// once the set is not empty. (callers declare it as Redbook *getRedbookObj() / getRedbook(); the mangled name is the same)
CDAudio *getRedbookObj()
{
   SimSet *set = dynamic_cast<SimSet *>(SimGame::get()->getManager(2)->findObject(SimRedbookSetId));
   if (!set)
      return 0;
   else if (!set->size())
      return 0;
   else
      return dynamic_cast<CDAudio *>(*set->begin());
}

// 0x55aacc: called by ESMain::messageLoop when the window loses/regains the foreground: saves the playlist and stops, or restores it
// and plays the entry that was playing
void CDAudio::focusChanged()
{
   static int savedIndex = 0;
   static Vector<UInt32> savedPlaylist;
   if (GWMain::foreground)   // 0x75796c (written by GWMain::messageLoop; mainMenuDelegate_p.h's gConsoleHooked is the same address)
   {
      nextIndex = savedIndex;
      playlist = savedPlaylist;
      nextIndex--;
      if (nextIndex < 0)
         nextIndex = playlist.size() - 1;
      if (stopped == 0)
         playNext();
   }
   else
   {
      int wasStopped = stopped;
      savedIndex = nextIndex;
      savedPlaylist = playlist;
      stop();
      stopped = wasStopped;
   }
}

// ---- ShellMusic
ShellMusic *shellMusic = 0;   // 0x6e9010

IMPLEMENT_PERSISTENT_TAG(ShellMusic, FOURCC('S', 'H', 'M', 'C'));   // 0x55abbc getClass, 0x55b03c static init

// 0x55abc4
ShellMusic::ShellMusic()
{
   handle = 0;
   fade = 0;
}

// 0x55abe4 slot 13
bool ShellMusic::onAdd()
{
   if (!Parent::onAdd())
      return false;
   shellMusic = this;
   return true;
}

// 0x55ac00: begins the shell music unless the preference says no
void startShellMusic()
{
   ShellMusic *s = shellMusic;
   if (s && !s->handle && Console->getBoolVariable("$pref::playShellMusic", true))
   {
      s->fade = 0;
      s->handle = Sfx::Manager::Play(SimGame::get()->getManager(2), 0x708cb);
      updateShellMusicVolume(Sfx::convertFromLinear(Sfx::Manager::sm_2dVolumeAtten));
   }
}

// 0x55ac80
void stopShellMusic()
{
   ShellMusic *s = shellMusic;
   if (s && s->handle)
   {
      Sfx::Manager::Stop(SimGame::get()->getManager(2), s->handle);
      s->handle = 0;
      s->fade = 0;
   }
}

// 0x55acd4: refreshes the handle after the sound system was restarted
void applyMusicSetting()
{
   ShellMusic *s = shellMusic;
   if (s && s->handle)
   {
      s->fade = 0;
      Sfx::Manager *sfx = Sfx::Manager::find(SimGame::get()->getManager(2));
      s->handle = sfx->selectHandle(s->handle);
   }
}

// 0x55ad1c
void updateShellMusicVolume(float vol)
{
   ShellMusic *s = shellMusic;
   if (s && s->handle)
   {
      Sfx::Manager *sfx = Sfx::Manager::find(SimGame::get()->getManager(2));
      s->handle = sfx->selectHandle(s->handle);
      sfx->setVolume(vol);
   }
}

// 0x55ad70 (GUESS name 0.2: called with 1 when the briefing starts, 0 when it ends): fades the music out (1) or back in (2), stepped by processEvent
void shellMusicDuck(bool on)
{
   ShellMusic *s = shellMusic;
   if (s && s->handle)
   {
      s->fade = 0;
      int mode = 2;
      if (!on)
         mode--;
      s->fade = mode;
      SimManager *m = SimGame::get()->getManager(2);
      SimMessageEvent::post(s, m->getCurrentTime() + 0.1f, 0);
   }
}

// 0x55ae28 slot 8: one fade step per message event
bool ShellMusic::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimMessageEventType:
         if (!handle)
            fade = 0;
         if (fade)
         {
            Sfx::Manager *sfx = Sfx::Manager::find(manager);
            handle = sfx->selectHandle(handle);
            float vol = sfx->getVolume();
            if (fade == 2)
            {
               float limit = 1.0f;
               if (vol >= limit)
                  break;
               vol = vol * 0.9f + 1.5f;
               if (vol > limit)
               {
                  vol = limit;
                  fade = 0;
               }
               else
                  SimMessageEvent::post(this, manager->getCurrentTime() + 0.1f, 0);
               sfx->setVolume(vol);
            }
            else
            {
               float limit = Sfx::convertFromLinear(Sfx::Manager::sm_2dVolumeAtten);
               if (vol <= limit)
                  break;
               vol = vol * 0.6f;
               if (vol < limit)
               {
                  vol = limit;
                  fade = 0;
               }
               else
                  SimMessageEvent::post(this, manager->getCurrentTime() + 0.1f, 0);
               sfx->setVolume(vol);
            }
            return true;
         }
   }
   return false;
}
