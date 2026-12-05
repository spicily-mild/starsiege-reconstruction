# C25 irc: combos of declaration shape in the kick case and case 0x1adc8; prints strict % per variant.
# usage: run2.py [variant]  (with a name: leaves that variant in recon/program/code/dlgIRCChat_c25irc.cpp)
import subprocess,sys,os
R='/home/olli/claude/transfer/linux_kit/starsiege'
src=open(R+'/recon/program/code/dlgIRCChat.cpp').read()
def rep(s,a,b):
    assert a in s,a[:40]; return s.replace(a,b)
room_old='''         const char *room;
         const char *str;
         if (message == 0x1adb1 && (room = Console->getVariable("$IRCMsg::InviteChannel")) != NULL && *room)
         {
            sprintf(buf, "/join %s", room);
            ircClient->send(buf);
         }
'''
room_new='''         const char *str;
         if (message == 0x1adb1)
         {
            const char *room = Console->getVariable("$IRCMsg::InviteChannel");
            if (room && *room)
            {
               sprintf(buf, "/join %s", room);
               ircClient->send(buf);
            }
         }
'''
base=rep(src,room_old,room_new)
k_old='''         IRCClient::Channel *channel = ircClient->findChannel(NULL, false);
         const char *nick = Console->getVariable("$IRCMsg::KickPerson");
'''
K={'k0':k_old,
'ka':'''         const char *nick;
         IRCClient::Channel *channel = ircClient->findChannel(NULL, false);
         nick = Console->getVariable("$IRCMsg::KickPerson");
'''}
c_old='''         const char *server;
         const char *nick;
         int port;
         const char *real;
'''
C={'c0':c_old,
'cnf':'''         const char *nick;
         const char *server;
         int port;
         const char *real;
''',
'cpl':'''         const char *server;
         const char *nick;
         const char *real;
         int port;
''',
'cnpl':'''         const char *server;
         const char *real;
         const char *nick;
         int port;
'''}
b2=rep(base,k_old,K['ka'])
V={'ka':b2}
E={
'swapcmp':('strcmp(me->nick, nick) || strcmp(me->real, real)','strcmp(me->real, real) || strcmp(me->nick, nick)'),
'strlenorder':('strlen(nick) && strlen(real) && strlen(server)','strlen(server) && strlen(nick) && strlen(real)'),
'strlenorder2':('strlen(nick) && strlen(real) && strlen(server)','strlen(real) && strlen(nick) && strlen(server)'),
'cmpport':('stricmp(server, Console->getVariable("$IRC::Server")) || port != Console->getIntVariable("$IRC::ServerPort", 0)','port != Console->getIntVariable("$IRC::ServerPort", 0) || stricmp(server, Console->getVariable("$IRC::Server"))'),
'cmpport2':('port != Console->getIntVariable("$IRC::ServerPort", 0)','Console->getIntVariable("$IRC::ServerPort", 0) != port'),
'nickcheck':('if (strlen(nick) && strlen(real) && strlen(server))','if (nick && strlen(nick) && strlen(real) && strlen(server))'),
}
me_old='''         if (me)
         {
            if (strcmp(me->nick, nick) || strcmp(me->real, real))
            {
               sprintf(buf, "/nick %s", nick);
               ircClient->send(buf);
            }
         }
'''
V['mecond']=rep(b2,me_old,'''         if (me && (strcmp(me->nick, nick) || strcmp(me->real, real)))
         {
            sprintf(buf, "/nick %s", nick);
            ircClient->send(buf);
         }
''')
V['mecond2']=rep(b2,me_old,'''         if (me != NULL && (strcmp(me->nick, nick) != 0 || strcmp(me->real, real) != 0))
         {
            sprintf(buf, "/nick %s", nick);
            ircClient->send(buf);
         }
''')
for k,(a,b) in E.items(): V[k]=rep(b2,a,b)
names=sys.argv[1:] or [k for k in V if k.startswith('me')]
for k in names:
    open(R+'/recon/program/code/dlgIRCChat_c25irc.cpp','w').write(V[k])
    o=subprocess.run(['.venv/bin/python','-I','scripts/try_func.py','recon/program/code/dlgIRCChat_c25irc.cpp','onDialogPop','0x52bebc'],cwd=R,env=dict(os.environ,SS_WORK='work/c25_irc'),capture_output=True,text=True).stdout
    print(k,o.splitlines()[0] if o else '?')
