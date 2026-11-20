// Reconstruction (partial file, twin integration). Retail 1.000 0x49a5f0-0x49a614 (1 function, 37 B, no _DATA).
// Code from recon/twins/left1.cpp (twin left1: CMDConsole::addConsumer, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the console's consumer list append.
// CMDVec::push_back and increment are inline in the twin and in retail; CMDVec::resize is the out-of-line callee.
// No virtual function, no vtable, no string literals.
struct CMDConsumer_g;
struct CMDVec_g
{
   int element_count;
   int array_size;
   short block_size;
   short flags;
   CMDConsumer_g **array;
   bool resize(int);
   void increment() { if (++element_count > array_size) resize(element_count); }
   void push_back(CMDConsumer_g *const &x) { increment(); array[element_count - 1] = x; }
};
struct CMDConsole_g
{
   char _pad0[4];
   CMDVec_g consumerList;
   void addConsumer(CMDConsumer_g *consumer);
};

// 0x49a5f0
void CMDConsole_g::addConsumer(CMDConsumer_g *consumer)
{
   consumerList.push_back(consumer);
}
