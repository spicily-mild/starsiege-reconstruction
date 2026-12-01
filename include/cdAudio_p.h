// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/cdAudio.cpp (the 1999 file holding CDAudio and
// ShellMusic, retail 0x55a65c-0x55b1fc). All member names are GUESSES (0.2-0.4) unless a Tribes name is given. Evidence:
//  CDAudio: RTTI 136 B = 0x88, base Redbook@0 (108 B = 0x6c, Tribes redbook.h; Redbook::Redbook is called by the constructor), vtable 0x6e9170 with 29 slots
//   = Redbook's; it overrides slot 8 processEvent (0x55a930), slot 25 stop (0x55a808) and slot 28 onPlayStopped (0x55a79c); Redbook's virtual
//   order play 23, playAll 24, stop 25, pause 26, resume 27, onPlayStopped 28 (redbook.h). Members behind Redbook (accesses of 0x55a69c-0x55aacc):
//   +0x6c Vector<UInt32> playlist (default block size 5: `mov dx,5` before the Vector constructor call; elements compared unsigned), +0x7c int
//   nextIndex (the next playlist entry), +0x80 bool fading (volume fade-out running), +0x84 int stopped (1 = the playlist was stopped or
//   replaced, so a track end must not start the next one). The constructor stores 0x28a into SimObject::id (+0x3c). 0x55a65c is its only 1999 constructor use.
//  ShellMusic: RTTI 84 B = 0x54, base SimObject@0 (0x4c), vtable 0x6e9108 (23 slots = SimObject's), TaggedClass tag 'SHMC' (0x55b052). Members
//   +0x4c SFX_HANDLE handle (the playing 2D sound, id 0x708cb), +0x50 int fade (0 none, 1 fading out, 2 fading in).
//   The file's functions on the one instance (0x6e9010, set by onAdd) are free functions (callers: mainMenuDelegate, optionsDelegate, guiSlider, spMainDelegate ...).
#ifndef _CDAUDIO_P_H_
#define _CDAUDIO_P_H_

#include "simBase.h"
#include "simEv.h"
#include "console.h"
#include "simGame.h"
#include "soundFX.h"
#include "persist.h"
#include "redbook.h"

class CDAudio : public Redbook
{
public:
   typedef Redbook Parent;
   CDAudio();                                   // 0x55a65c
   void playTracks(int count, const UInt32 *tracks);  // 0x55a69c (command 0 of CDAudioCommandEvent; GUESS name 0.3 and signature: retail calls Redbook::play virtually from playNext, so it is not named play; the PlayerManager stand-in has play(int, const int *))
   virtual void onPlayStopped();                // 0x55a79c slot 28
   void clearPlaylist();                        // 0x55a7bc (command 3; GUESS name 0.3)
   void stopFaded();                            // 0x55a7d4 (command 2; GUESS name 0.3)
   virtual void stop();                         // 0x55a808 slot 25
   void beginFadeOut();                         // 0x55a83c (GUESS name 0.3)
   void stopNow();                              // 0x55a8d0 (GUESS name 0.3)
   bool isFadingOut();                          // 0x55a8f0 (GUESS name 0.3)
   void playNext();                             // 0x55a8f8 (GUESS name 0.3)
   bool processEvent(const SimEvent *event);    // 0x55a930 slot 8
   void focusChanged();                         // 0x55aacc (GUESS name 0.3; esMain.cpp's FocusObj::focusChanged)

private:
   Vector<UInt32> playlist;   // +0x6c
   int nextIndex;             // +0x7c
   bool fading;               // +0x80
   int stopped;               // +0x84
};

class ShellMusic : public SimObject
{
public:
   typedef SimObject Parent;
   DECLARE_PERSISTENT(ShellMusic);
   ShellMusic();                                // 0x55abc4
   virtual bool onAdd();                        // 0x55abe4 slot 13
   virtual bool processEvent(const SimEvent *event);   // 0x55ae28 slot 8

   SFX_HANDLE handle;         // +0x4c
   int fade;                  // +0x50
};

CDAudio *getRedbookObj();                       // 0x55aa48 (GUESS name 0.3)
void startShellMusic();                         // 0x55ac00
void stopShellMusic();                          // 0x55ac80
void applyMusicSetting();                       // 0x55acd4
void updateShellMusicVolume(float vol);         // 0x55ad1c
void shellMusicDuck(bool on);                   // 0x55ad70

#endif
