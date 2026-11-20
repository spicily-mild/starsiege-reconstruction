// Reconstruction (partial file, twin integration). Retail 1.000 0x5aed14-0x5aed56 (1 function, 67 B, no _DATA).
// Code from recon/twins/left1_left1_j05.cpp (twin left1 / job05, IRCClient::findPerson, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The only callee is the C runtime stricmp (not a swapped file).

int __cdecl stricmp(const char *, const char *);   // C runtime
struct Person_g { char _pad[0xc]; char *nick; };
struct PersonVec_g
{
   int count;
   char _pad[0xc - 4];
   Person_g **data;
   Person_g **begin() { return data; }
   Person_g **end() { return data + count; }
};
struct IRCClient_g
{
   char _pad0[0xa0];
   PersonVec_g people;
   Person_g *findPerson(const char *nick);
};

// 0x5aed14
Person_g *IRCClient_g::findPerson(const char *nick)
{
   Person_g **itr;
   for (itr = people.begin(); itr != people.end(); itr++)
      if (stricmp((*itr)->nick, nick) == 0)
         return *itr;
   return 0;
}
