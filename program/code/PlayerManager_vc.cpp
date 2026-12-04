// Reconstruction (Starsiege-only; a single-function part cut from PlayerManager.cpp, retail 1.000 0x41ccc0 chooseTeam). pm_rest run,
// 2026-12-03. EXPERIMENT: its `int count[4] = { 0 }` template is the 16 B at _DATA 0x6b76e0 (after the file's globals, before all
// literals); a part whose data lies BEFORE the data of an earlier-code part (PlayerManager_pa: 0x6b83b7) may not be placeable;
// swap_preflight says. Name GUESS (0.4).
#include "simBase.h"
#include "PlayerManager_p.h"
#include "SaveGame.h"

// reconstruction (retail 1.000, 0x41ccc0, 200 B): the team with the fewest players among the allowed ones; with team play off,
// team 4 (bit 2); with the global 0x74d85c set, the asked-for team. The {0} array is copied from a template at 0x6b76e0.
// 0x41ccc0
BYTE PlayerManager::chooseTeam(BYTE team)
{
   if (gFlag_74d85c)
      return team;
   if (!teamPlay)
      return 4;
   int count[4] = { 0, 0, 0, 0 };
   int i;
   for (i = 0; i < clients.size(); i++)
      count[sub_4194c4(clients[i]->team)]++;
   BYTE mask = !teamPlay ? 0xf : allowedTeams;
   for (i = 0; i < 4; i++)
      if (!((1 << i) & mask))
         count[i] = 30000;
   int best = 0;
   int min = count[0];
   for (i = 1; i < 4; i++)
      if (count[i] < min)
      {
         min = count[i];
         best = i;
      }
   return 1 << best;
}
