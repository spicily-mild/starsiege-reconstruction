# usage: run.py  -- applies each variant (old->new replacement on the room block) to a copy and prints try_func strict %
import subprocess,sys,re,os
R='/home/olli/claude/transfer/linux_kit/starsiege'
src=open(R+'/recon/program/code/dlgIRCChat.cpp').read()
old='''         const char *room;
         const char *str;
         if (message == 0x1adb1 && (room = Console->getVariable("$IRCMsg::InviteChannel")) != NULL && *room)
         {
            sprintf(buf, "/join %s", room);
            ircClient->send(buf);
         }
'''
V={
'base':old,
'nested':'''         const char *str;
         if (message == 0x1adb1)
         {
            const char *room = Console->getVariable("$IRCMsg::InviteChannel");
            if (room && *room)
            {
               sprintf(buf, "/join %s", room);
               ircClient->send(buf);
            }
         }
''',
'nested_str_first':'''         const char *str;
         if (message == 0x1adb1)
         {
            const char *room = Console->getVariable("$IRCMsg::InviteChannel");
            if (room != NULL && *room != 0)
            {
               sprintf(buf, "/join %s", room);
               ircClient->send(buf);
            }
         }
''',
}

base=V['nested']
kick_old='''         IRCClient::Channel *channel = ircClient->findChannel(NULL, false);
         const char *nick = Console->getVariable("$IRCMsg::KickPerson");
         if (nick && channel)'''
K={'k0':kick_old,
'k_swapdecl':'''         const char *nick = Console->getVariable("$IRCMsg::KickPerson");
         IRCClient::Channel *channel = ircClient->findChannel(NULL, false);
         if (nick && channel)''',
'k_cond':kick_old.replace("nick && channel","channel && nick"),
'k_swapdecl_cond':'''         const char *nick = Console->getVariable("$IRCMsg::KickPerson");
         IRCClient::Channel *channel = ircClient->findChannel(NULL, false);
         if (channel && nick)''',
'k_chan_first_call':'''         IRCClient::Channel *channel = ircClient->findChannel(NULL, false);
         const char *nick = Console->getVariable("$IRCMsg::KickPerson");
         if (channel != NULL && nick != NULL)''',
}
P={'p0':'','p_nickdecl':'X'}
base_src=src.replace(old,base)
V={}
for k,v in K.items():
    assert kick_old in base_src
    V[k]=base_src.replace(kick_old,v)
for k,v in V.items():
    open(R+'/recon/program/code/dlgIRCChat_c25irc.cpp','w').write(v)
    o=subprocess.run(['.venv/bin/python','-I','scripts/try_func.py','recon/program/code/dlgIRCChat_c25irc.cpp','onDialogPop','0x52bebc'],cwd=R,env=dict(os.environ,SS_WORK='work/c25_irc'),capture_output=True,text=True).stdout
    print(k,o.splitlines()[0] if o else '?')
if len(sys.argv)>1:
    open(R+"/recon/program/code/dlgIRCChat_c25irc.cpp","w").write(V[sys.argv[1]])
sys.exit()
for k,v in V.items():
    assert old in src
    open(R+'/recon/program/code/dlgIRCChat_c25irc.cpp','w').write(src.replace(old,v))
    o=subprocess.run(['.venv/bin/python','-I','scripts/try_func.py','recon/program/code/dlgIRCChat_c25irc.cpp','onDialogPop','0x52bebc'],cwd=R,env=dict(os.environ,SS_WORK='work/c25_irc'),capture_output=True,text=True).stdout
    print(k,o.splitlines()[0] if o else '?')
