// Reconstruction (retail 1.000 0x5528b8-0x552f78, part 1 of the mission-brief file): the mission brief's sound volume, the
// MissionBriefLoad/Flush/Echo commands and the reload. FILE NAME AND ALL NAMES ARE GUESSES (0.3) unless said otherwise: retail's own
// message names the class "MissionBrief::Info"; MissionBriefInfo/MissionBriefObjective/DropPoint are the block names registered by
// FearDynamicDataPlugin (types 3, 2, 6), whose field names give the member names below; missionBriefLoad/Flush/Echo are the names
// FearDynamicDataPlugin_p.h already uses; gMissionBriefInfo is the name the swapped vehCustController_p4 uses for 0x6e8448.
// sources.py MissionBrief: nothing in tribes, forks or the June 1999 debug build.
// Bounds, from retail evidence:
//  - starts at 0x5528b8: datRegistry_p2.cpp (the encyclopedia file) ends at 0x5528b8 with its Vector instance (file end there);
//  - the file goes on past this part: 0x552f78/0x552fd0 (pair-vector add helpers used only by 0x55302c), 0x55302c (Reporter::report in
//    vehicle_p.h/staticShape_p.h, data 0x74c13c, a global of this file: the static constructor 0x5531fc builds 0x74c10c, 0x74c11c,
//    0x74c12c, 0x74c13c/0x74c14c and 0x74c15c), the static ctor/dtor 0x5531fc/0x553254, the Vector instances 0x5532b0-0x55355c and
//    inline communals to 0x553650; 0x553650 (makeFileName "%07d") is the SaveGame file's head.
//  - data: 0x6e8448 (gMissionBriefInfo, the file's one initialised global) to 0x6e8648, dword-aligned at both ends; all literals of the
//    file are in this part.
// Retail quirks kept: the echo prints the CinematicSmk line with the CinematicRec field (tests +0x44, prints +0x40); "Objetive" is
// retail's spelling.
#include "missionBrief_p.h"
#include <simBase.h>
#include <simResource.h>
#include <string.h>

MissionBriefInfo *gMissionBriefInfo = 0;          // retail 0x6e8448

// 0x5528b8 (callers: ESMain::onExit, PlayDelegate, DebriefDelegate). Keeps the brief's sound volume (soundVol, +0x48) open in the
// resource manager and closes every other volume this file opened. Name a guess (0.3).
void missionBriefSetVolumes(SimManager *manager)
{
   StringTableEntry vol = 0;
   if(gMissionBriefInfo && gMissionBriefInfo->soundVol)
   {
      vol = stringTable.insert(gMissionBriefInfo->soundVol, false);
      if(!isVolumeOpen(manager, vol))
      {
         SimResource::get(manager)->addVolume(vol);
         missionBriefVolumes.push_back(vol);
      }
   }
   int i;
   for(i = netVolumes.size() - 1; i >= 0; i--)
      if(vol != netVolumes[i])
         closeNetVolume(manager, netVolumes[i]);
   for(i = missionBriefVolumes.size() - 1; i >= 0; i--)
      if(vol != missionBriefVolumes[i])
      {
         SimResource::get(manager)->removeVolume(missionBriefVolumes[i]);
         missionBriefVolumes.erase(i);
      }
}

void missionBriefLoad()
{
   if(gMissionBriefInfo || primaryObjectives.size() || secondaryObjectives.size())
      Console->printf("MissionBrief::Info is already loaded, call flush first");
   else
   {
      int i;
      Vector<DatEntry> &points = datRegistry.lists[6];
      for(i = 0; i < points.size(); i++)
      {
         DropPoint *point = (DropPoint *) points[i].object;
         dropPoints.push_back(point);
      }
      Vector<DatEntry> &infos = datRegistry.lists[3];
      if(infos.size())
         gMissionBriefInfo = (MissionBriefInfo *) infos[0].object;
      Vector<DatEntry> &objectives = datRegistry.lists[2];
      for(int j = 0; j < objectives.size(); j++)
      {
         MissionBriefObjective *obj = (MissionBriefObjective *) objectives[j].object;
         if(obj->isPrimary)
            primaryObjectives.push_back(obj);
         else
            secondaryObjectives.push_back(obj);
      }
      reporter.reset();
   }
}

void missionBriefFlush()
{
   gMissionBriefInfo = 0;
   dropPoints.setSize(0);
   primaryObjectives.setSize(0);
   secondaryObjectives.setSize(0);
   datRegistry.deleteList(2);
   datRegistry.deleteList(3);
   datRegistry.deleteList(6);
}

// 0x552bc8 (callers: ESCSDelegate::onConnectionDropped, HudDlgObjectives::onAdd/onPreRender, DebriefDelegate::onAdd): loads the brief
// again when the registry holds objectives that are not in the lists. Name a guess (0.3).
void missionBriefReload()
{
   if(primaryObjectives.size() + secondaryObjectives.size() != datRegistry.lists[2].size())
   {
      gMissionBriefInfo = 0;
      dropPoints.setSize(0);
      primaryObjectives.setSize(0);
      secondaryObjectives.setSize(0);
      missionBriefLoad();
   }
}

void missionBriefEcho()
{
   if(gMissionBriefInfo)
   {
      Console->printf("MissionBriefInfo title: %s, dateOnMissionEnd: %d", gMissionBriefInfo->title, gMissionBriefInfo->dateOnMissionEnd);
      Console->printf(" Planet:      %s", gMissionBriefInfo->planet);
      Console->printf(" Location:    %s", gMissionBriefInfo->location);
      Console->printf(" Campaign:    %s", gMissionBriefInfo->campaign);
      Console->printf(" Short Desc:  %s", gMissionBriefInfo->shortDesc);
      Console->printf(" Long Desc:   %s", gMissionBriefInfo->longDescRichText);
      Console->printf(" Success:     %s", gMissionBriefInfo->successDescRichText);
      Console->printf(" Failure:     %s", gMissionBriefInfo->failDescRichText);
      Console->printf(" Media:       %s", gMissionBriefInfo->media);
      Console->printf(" Success WAV: %s", gMissionBriefInfo->successWavFile);
      Console->printf(" NextMission: %s", gMissionBriefInfo->nextMission);
      Console->printf(" CinematicRec: %s", gMissionBriefInfo->endCinematicRec ? gMissionBriefInfo->endCinematicRec : "");
      Console->printf(" CinematicSmk: %s", gMissionBriefInfo->endCinematicSmk ? gMissionBriefInfo->endCinematicRec : "");
   }
   int i;
   for(i = 0; i < primaryObjectives.size(); i++)
   {
      Console->printf("PrimaryObjetive status: %s", primaryObjectives[i]->status);
      Console->printf(" Short Txt:   %s", primaryObjectives[i]->shortTxt);
      Console->printf(" Long  Txt:   %s", primaryObjectives[i]->longTxt);
      Console->printf(" Bmp:         %s", primaryObjectives[i]->bmpName);
   }
   for(i = 0; i < secondaryObjectives.size(); i++)
   {
      Console->printf("SecondaryObjetive status: %s", secondaryObjectives[i]->status);
      Console->printf(" Short Txt:   %s", secondaryObjectives[i]->shortTxt);
      Console->printf(" Long  Txt:   %s", secondaryObjectives[i]->longTxt);
      Console->printf(" Bmp:         %s", secondaryObjectives[i]->bmpName);
   }
   for(i = 0; i < dropPoints.size(); i++)
   {
      Console->printf("Drop Point %d: %s", i + 1, dropPoints[i]->name);
      Console->printf(" %s", dropPoints[i]->desc);
   }
}
