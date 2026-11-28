// Reconstruction (retail 1.000), Starsiege-only: the delegates' persistence block (see persistent_p.h for bounds and evidence).
#include "persistent_p.h"

namespace SimGui
{
Persistent::TaggedClass<HostDelegate> tHost(FOURCC('D','G','h','o'));
Persistent::AbstractTaggedClass *HostDelegate::getClass() { return &tHost; }
Persistent::TaggedClass<JoinDelegate> tJoin(FOURCC('D','G','j','o'));
Persistent::AbstractTaggedClass *JoinDelegate::getClass() { return &tJoin; }
Persistent::TaggedClass<SplashDelegate> tSplash(FOURCC('D','G','s','p'));
Persistent::AbstractTaggedClass *SplashDelegate::getClass() { return &tSplash; }
Persistent::TaggedClass<OptionsDelegate> tOptions(FOURCC('D','G','o','p'));
Persistent::AbstractTaggedClass *OptionsDelegate::getClass() { return &tOptions; }
Persistent::TaggedClass<MainMenuDelegate> tMainMenu(FOURCC('D','G','m','m'));
Persistent::AbstractTaggedClass *MainMenuDelegate::getClass() { return &tMainMenu; }
Persistent::TaggedClass<PlayDelegate> tPlay(FOURCC('D','G','p','y'));
Persistent::AbstractTaggedClass *PlayDelegate::getClass() { return &tPlay; }
Persistent::TaggedClass<DedicatedDelegate> tDedicated(FOURCC('D','G','d','d'));
Persistent::AbstractTaggedClass *DedicatedDelegate::getClass() { return &tDedicated; }
Persistent::TaggedClass<WaitRoomDelegate> tWaitRoom(FOURCC('D','G','w','r'));
Persistent::AbstractTaggedClass *WaitRoomDelegate::getClass() { return &tWaitRoom; }
Persistent::TaggedClass<RecPlayerDelegate> tRecPlayer(FOURCC('D','G','r','p'));
Persistent::AbstractTaggedClass *RecPlayerDelegate::getClass() { return &tRecPlayer; }
Persistent::TaggedClass<SPMainDelegate> tSPMain(FOURCC('D','G','s','s'));
Persistent::AbstractTaggedClass *SPMainDelegate::getClass() { return &tSPMain; }
Persistent::TaggedClass<IntroDelegate> tIntro(FOURCC('D','G','i','n'));
Persistent::AbstractTaggedClass *IntroDelegate::getClass() { return &tIntro; }
Persistent::TaggedClass<LoadingDelegate> tLoading(FOURCC('D','G','l','d'));
Persistent::AbstractTaggedClass *LoadingDelegate::getClass() { return &tLoading; }
Persistent::TaggedClass<VehLabDelegate> tVehLab(FOURCC('D','G','v','l'));
Persistent::AbstractTaggedClass *VehLabDelegate::getClass() { return &tVehLab; }
Persistent::TaggedClass<VehDepotDelegate> tVehDepot(FOURCC('D','G','v','p'));
Persistent::AbstractTaggedClass *VehDepotDelegate::getClass() { return &tVehDepot; }
Persistent::TaggedClass<OmniwebDelegate> tOmniweb(FOURCC('D','G','o','w'));
Persistent::AbstractTaggedClass *OmniwebDelegate::getClass() { return &tOmniweb; }
Persistent::TaggedClass<ProfileDelegate> tProfile(FOURCC('D','G','p','f'));
Persistent::AbstractTaggedClass *ProfileDelegate::getClass() { return &tProfile; }
Persistent::TaggedClass<SaveLoadDelegate> tSaveLoad(FOURCC('D','G','s','l'));
Persistent::AbstractTaggedClass *SaveLoadDelegate::getClass() { return &tSaveLoad; }
Persistent::TaggedClass<RecruitDelegate> tRecruit(FOURCC('D','G','r','c'));
Persistent::AbstractTaggedClass *RecruitDelegate::getClass() { return &tRecruit; }
Persistent::TaggedClass<DebriefDelegate> tDebrief(FOURCC('D','G','d','b'));
Persistent::AbstractTaggedClass *DebriefDelegate::getClass() { return &tDebrief; }
Persistent::TaggedClass<SmkCinDelegate> tSmkCin(FOURCC('D','G','s','c'));
Persistent::AbstractTaggedClass *SmkCinDelegate::getClass() { return &tSmkCin; }
Persistent::TaggedClass<MapViewDelegate> tMapView(FOURCC('D','G','m','v'));
Persistent::AbstractTaggedClass *MapViewDelegate::getClass() { return &tMapView; }
Persistent::TaggedClass<InputConfigDelegate> tInputConfig(FOURCC('D','G','i','c'));
Persistent::AbstractTaggedClass *InputConfigDelegate::getClass() { return &tInputConfig; }
Persistent::TaggedClass<TrainingDelegate> tTraining(FOURCC('D','G','t','n'));
Persistent::AbstractTaggedClass *TrainingDelegate::getClass() { return &tTraining; }
Persistent::TaggedClass<IRCDelegate> tIRC(FOURCC('D','G','i','r'));
Persistent::AbstractTaggedClass *IRCDelegate::getClass() { return &tIRC; }
Persistent::TaggedClass<ScrambleDelegate> tScramble(FOURCC('D','G','s','b'));
Persistent::AbstractTaggedClass *ScrambleDelegate::getClass() { return &tScramble; }
Persistent::TaggedClass<TheTeamDelegate> tTheTeam(FOURCC('D','G','t','t'));
Persistent::AbstractTaggedClass *TheTeamDelegate::getClass() { return &tTheTeam; }
Persistent::TaggedClass<TutorialDelegate> tTutorial(FOURCC('D','G','t','u'));
Persistent::AbstractTaggedClass *TutorialDelegate::getClass() { return &tTutorial; }
};
