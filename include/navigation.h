// Reconstruction (retail 1.000, Starsiege-only; every class, member and function name is a GUESS, confidence 0.3-0.5, unless a retail string or the RTTI
// gives it: "Navigation" (RTTI size 639184 = 0x9c0d0, base SimObject, vtable 0x6c69cc, 23 slots) and its nested "Navigation::SpecialPoint" and "BitVector"
// are named by the three type descriptors at 0x487bac-0x487df0; the strings "search time = %d~, avg = %d~, space = %4..." (0x48473c) and "nav build time =
// %d cycles" (0x486c18) say what the two big functions do). Private header of navigation*.cpp; nothing else includes it.
//
// What the class is (evidence: the code only): a path-finding grid for AI vehicles on the terrain. The build function 0x486c18 (run on message 0x443 of
// event 0x401) reads the terrain's grid block (heights), keeps per 4x4 height cell of a 64x64 grid the maximum height and four slopes, lays 40 random points
// and two 5x5 point lattices over the map, links neighbours with edges and builds a node graph (points vector). A query 0x442 (processQuery) runs an A*
// search (open list = a binary heap of 0x3fff entries inside the object) from one world position to another and returns a Vector<Point2F> of way points.
//
// Layout (retail offsets; SimObject is 0x4c bytes here, as the constructor 0x485cec shows):
//   +0x4c  bool  built            set at the end of the build (0x486c18); every query returns 0 until then
//   +0x50  int   buildTime        cleared by the build ("nav build time = %d cycles" is printed from it)
//   +0x54  uint  searchTime       total of the search times; +0x58 uint searchCount (the printf computes the average)
//   +0x5c  SimTerrain *terrain    the manager's object 8 (dynamic_cast)
//   +0x60  NavOpenList open       heap of node indices + 0x4000 24-byte search nodes (0x70008 bytes)
//   +0x70068 NavCell cells[0x1000]  64x64 cells of 0x1c bytes (maximum height, four slopes, the list of links 0x70080)
//   +0x8c068 BitVector visited, +0x8c078 BitVector blocked (0x480 words = 192x192 bits), +0x8c088 BitVector closed (one bit per node)
//   +0x8c098 Vector<SpecialPoint> points  (count 0x8c098, array 0x8c0a4; the nodes are 0x34 bytes)
//   +0x8c0a8 cost function pointer (set from the query's last word by processQuery)
//   +0x8c0ac unsigned char noise[256*256]
//   +0x9c0ac goalNode  +0x9c0b0 goalCell (Point2I)  +0x9c0b8 goalPos (Point2F)  +0x9c0c0 lineA +0x9c0c4 lineB +0x9c0c8 goalCost +0x9c0cc lineC
// Total 0x9c0d0.
#ifndef _NAVIGATION_H_
#define _NAVIGATION_H_

#include <simBase.h>
#include <simEv.h>
#include <simTerrain.h>
#include <m_point.h>
#include <m_base.h>
#include <tBitVector.h>
#include <tVector.h>
#include <new.h>
#include <simContainer.h>
#include <simCollision.h>
#include <persist.h>
#include <streamio.h>

// GUESS: the callback at +0x8c0a8: called with the first int in eax and four floats on the stack (0x48473c, 0x484edc, 0x48536c)
typedef float (*NavCostFn)(int, float, float, float, float);

struct NavEdge { float length; float slope; int a; int b; };                     // 0x10, allocated by 0x485fe8 (GUESS)
struct NavLink { int node; short dir; short cell; float dist; float slope; };    // 0x10, allocated by 0x485e14 (GUESS)

struct NavCell                                                                    // 0x1c
{
   float roughness;          // +0
   float maxHeight;          // +4
   float slope[4];           // +8
   VectorPtr<NavLink *> *links;   // +0x18
   NavCell() { links = 0; }       // 0x4879d4
};

struct NavSearchNode                                                              // 0x18
{
   int   prev;
   float f;
   float g;
   Point2I pos;
   short dir;
   short node;
   NavSearchNode() {}             // 0x4879d0
};

struct NavOpenList                                                                // 0x70008
{
   int count;
   int nodeCount;
   int heap[0x4000];
   NavSearchNode nodes[0x4000];

   void push(short dir, int prev, const Point2I &pos, float h, float g, short node);
   void sift(int i);
   bool pop(int *out);
};

class Navigation : public SimObject
{
public:
   struct SpecialPoint                                                            // 0x34
   {
      int   type;
      float height;
      float noise;
      Point2F pos;
      NavLink *link2, *link4, *link6, *link8;       // the links of the four cell corners, by dir code
      VectorPtr<NavEdge *> edges;
      SpecialPoint() {}
   };

   bool  built;
   int   buildTime;
   unsigned searchTime;
   unsigned searchCount;
   SimTerrain *terrain;
   NavOpenList open;
   NavCell cells[0x1000];
   BitVector visited;
   BitVector blocked;
   BitVector closed;
   Vector<SpecialPoint> points;
   NavCostFn cost;
   unsigned char noise[256 * 256];
   int   goalNode;
   Point2I goalCell;
   Point2F goalPos;
   float lineA, lineB, goalCost, lineC;

   Navigation();
   ~Navigation();
   bool processEvent(const SimEvent *);
   bool processQuery(SimQuery *);

   Vector<Point2F> *search(Point2F *from, Point2F *to);        // 0x48473c
   void expandNode(int entry);                                  // 0x484edc (a search entry that is a graph node)
   void expandCell(int entry);                                  // 0x48536c (a search entry that is a map cell)
   NavLink *addLink(int dir, int node, Point2I *cell);        // 0x485e14
   void addEdge(int a, int b);                                  // 0x485fe8
   void nearest(Point2F *p, Point2I *cell, float *bestD, int *bestNode);   // 0x486114
   int  addNode(int link, int type, Point2F p);          // 0x486210
   void unlinkCell(int node, Point2I *cell);                    // 0x4866d4
   void unlinkEdge(int node, int other);                        // 0x486788
   void removeNode(int node);                                   // 0x486818
   void blockRect(Point2F *a, Point2F *b);                      // 0x486bb0
   void build();                                                // 0x486c18
   void makeNoise(GridBlock *block);                            // 0x487380
   float lineDistance(float *best, float *worst, Point2I *cell);   // 0x4852b8 (GUESS: distance of a cell from the start-goal line; keeps the smallest and the largest)
};

struct NavPathQuery : public SimQuery                                             // type 0x442
{
   Point2F from;
   Point2F to;
   Vector<Point2F> *path;
   NavCostFn cost;
};



// helpers of the file (inline in the 1999 sources; the retail code shows them expanded in every user)
Point2I *worldToCell(const Point2F &p, Point2I *out);       // 0x484464
float cellDistance(Point2I *a, Point2I *b);                  // 0x484658
float pointDistance(Point2F *a, Point2F *b, int kind);       // 0x4846c0

inline float dist2(const Point2F &a, const Point2F &b)
{
   return m_sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}
inline float dist2(const Point2F *a, const Point2F *b)
{
   return m_sqrt((a->x - b->x) * (a->x - b->x) + (a->y - b->y) * (a->y - b->y));
}

// absolute value as the retail code spells it: the expression is evaluated twice (compare with 0, then negate or not)
#define NAVABS(x) ((x) > 0.0f ? (x) : -(x))

// two coordinates closer than 1e-5 (inline in the 1999 sources, GUESS name; the retail test is `setb`, i.e. a bool return)
inline bool nearEq(float a, float b)
{
   return NAVABS(a - b) < 0.00001f;
}

// the world position of a cell corner (inline in retail: shl 14, lea *3, idiv 0xc0, add -0x6000, fild)
inline Point2F cellToWorld(const Point2I &c)
{
   return Point2F((float)((c.x * 0xc000) / 0xc0 - 0x6000), (float)((c.y * 0xc000) / 0xc0 - 0x6000));
}

// the cell index wrapped into the 64x64 grid (retail computes ((v + 0x80) & 0x8000003f) with the usual negative fix-up)
inline int wrap64(int v)
{
   return (v + 0x80) % 0x40;
}

// the link list of the 64x64 grid cell that holds the 192x192 cell c (GUESS: three 192-cells share a 64-cell?)
inline NavCell *cellOf(Navigation *nav, const Point2I *c)
{
   return &nav->cells[wrap64(c->y) * 0x40 + wrap64(c->x)];
}
inline NavCell *cellOf(Navigation *nav, const Point2I &c)
{
   return &nav->cells[wrap64(c.y) * 0x40 + wrap64(c.x)];
}

// the drop point group (0x488184-0x4882f0, the end block of this file): a SimGroup of drop point markers; lastIndex (+0x6c) is the round-robin position that
// placeAtDropPoint (0x487df0) advances (GUESS names; the persistence tag is 'ESDP' (0x50445345) from the static initialiser 0x4881d4, version 0)
class ESDropPointGroup : public SimGroup
{
public:
   int lastIndex;            // +0x6c
   DECLARE_PERSISTENT(ESDropPointGroup);      // t 0x6c6a28, getClass slot 5 0x488184
   Persistent::Base::Error read(StreamIO &sio, int a, int b);     // 0x48818c
   Persistent::Base::Error write(StreamIO &sio, int a, int b);    // 0x4881b0
   ESDropPointGroup() { lastIndex = 0; }
};

// the object placeAtDropPoint moves (GUESS: a Vehicle; only the shape pointer at +0x204 is used: its +0x50 / +0x54 floats are the box heights)
struct NavDropShape { char pad[0x50]; float up; float down; };
class NavDropTarget : public SimObject
{
public:
   char pad[0x204 - 0x4c];
   NavDropShape *shape;
};

bool placeAtDropPoint(NavDropTarget *obj, SimGroup *group, SimManager *mgr);   // 0x487df0

#endif
