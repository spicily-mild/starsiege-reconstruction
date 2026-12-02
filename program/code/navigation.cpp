// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source): the Navigation file, retail 0x484464-0x4882e8.
// See navigation.h for the layout and the names (all GUESSES). Bounds (evidence, nav 2026-11-23): 0x484010-0x484464 are shared helpers (callers: SimCameraOrbit,
// Tank, Flyer, Herc, c0w32), not this file. 0x484464 is the first function that reads Navigation's grid (cell of a world position). The Navigation vtable users
// are 0x485cec (constructor) and 0x486b04 (destructor); the type-descriptor block 0x487bac-0x487df0 (Navigation, BitVector, Vector<Navigation::SpecialPoint>)
// follows the template instances (Vector<Point2F> 0x4879e0-0x487ac4, Vector<SpecialPoint> 0x487ac4-0x487bac) and precedes the drop-point function 0x487df0.
// 0x488184-0x4882e8 is the ESDropPointGroup end block (TaggedClass<ESDropPointGroup>: static initialiser, destructor, create, read/write forwarders); the
// ESNavMarker file starts at 0x4882f0 (esNavMarker.cpp says: 0x4882e8 is slot 2 of TaggedClass<ESDropPointGroup>, the previous file's end block).
// The floating constants of each function sit in _TEXT after it (Borland).
#include <grdBlock.h>
#include <grdFile.h>
#include "navigation.h"
#include <string.h>
#include <m_base.h>
#include <console.h>
#include <math.h>

// 0x484464 (GUESS 0.4): the 192x192 cell of a world position (a cell is 256 units; the map is 49152 units wide, centred on 0)
Point2I *worldToCell(const Point2F &p, Point2I *out)
{
   int cx = ((int)p.x * 0xc0 + 0x480000) / 0xc000;
   int cy = ((int)p.y * 0xc0 + 0x480000) / 0xc000;
   out->x = cx;
   out->y = cy;
   return out;
}

// 0x4844b4 (GUESS 0.5): the open list of the search is a binary heap of node indices ordered by f = g + h; heap[0] is unused
void NavOpenList::push(short dir, int prev, const Point2I &pos, float h, float g, short node)
{
   int idx = nodeCount;
   if (idx != 0x3fff)
   {
      int j = nodeCount++;
      NavSearchNode *n = &nodes[j];
      n->dir = dir;
      n->f = g + h;
      n->g = g;
      n->pos = pos;
      n->prev = prev;
      n->node = node;
      int i = ++count;
      while (i > 1)
      {
         int p = i >> 1;
         float pf = nodes[heap[p]].f;
         if (pf <= nodes[j].f)
         {
            float d = pf - nodes[j].f;
            if (d <= 0.0f) d = -d;
            if (d >= 0.01f) break;
         }
         heap[i] = heap[p];
         i = p;
      }
      heap[i] = idx;
   }
}

// 0x4845a4 (GUESS 0.5): sift the entry at i down
void NavOpenList::sift(int i)
{
   int l = i * 2;
   int small;
   if (count < l || nodes[heap[i]].f <= nodes[heap[l]].f)
      small = i;
   else
      small = l;
   l++;
   if (l <= count && nodes[heap[l]].f < nodes[heap[small]].f)
      small = l;
   if (i != small)
   {
      int t = heap[i];
      heap[i] = heap[small];
      heap[small] = t;
      sift(small);
   }
}

// 0x484624 (GUESS 0.5): take the best entry
bool NavOpenList::pop(int *out)
{
   if (count == 0)
      return false;
   if (nodeCount == 0x3fff)
      return false;
   *out = heap[1];
   heap[1] = heap[count--];
   sift(1);
   return true;
}

// 0x484658 (GUESS 0.4): distance of two cells in 256-unit steps: diagonal steps cost 362 (256 * sqrt 2), straight ones 256
float cellDistance(Point2I *a, Point2I *b)
{
   int dx = a->x - b->x;
   int ax = dx > 0 ? dx : -dx;
   int dy = a->y - b->y;
   int ay = dy > 0 ? dy : -dy;
   int mn = ax < ay ? ax : ay;
   int mx = ax > ay ? ax : ay;
   return (float)mn * 362.0f + (float)(mx - mn) * 256.0f;
}

// 0x4846c0 (GUESS 0.4): distance of two positions; the kind 99 (the random points) counts half
float pointDistance(Point2F *a, Point2F *b, int kind)
{
   if (kind == 99)
      return dist2(*a, *b) * 0.5f;
   return dist2(*a, *b);
}

// 0x48473c (GUESS 0.4; "search time = %d~, avg = %d~, space = %4..." is printed from it): the A* search from one world position to another; returns the way
// points (a Vector<Point2F>) or 0
Vector<Point2F> *Navigation::search(Point2F *from, Point2F *to)
{
   if (!built)
      return 0;
   int startNode = addNode(-2, 0, *from);
   goalNode = addNode(-2, 0, *to);
   goalPos = *to;
   Point2I startCell;
   worldToCell(*to, &goalCell);
   worldToCell(*from, &startCell);
   if (goalCell.x < startCell.x)
      goalCell.x++;
   else if (startCell.x < goalCell.x)
      startCell.x++;
   if (goalCell.y < startCell.y)
      goalCell.y++;
   else if (startCell.y < goalCell.y)
      startCell.y++;
   Point2F n(-((float)goalCell.y - (float)startCell.y), (float)goalCell.x - (float)startCell.x);
   lineA = n.x;
   lineB = n.y;
   Point2F m(lineA, lineB);
   float len = m_sqrt(m.y * m.y + m.x * m.x);
   float inv = 1.0f / len;
   lineA *= inv;
   lineB *= inv;
   lineC = -((float)startCell.x * lineB + (float)startCell.y * lineA);
   NavCell *cell = cellOf(this, goalCell);
   int i = 0;
   NavLink *link = 0;
   while (i < cell->links->size() && (link = (*cell->links)[i], link->node != goalNode))
      i++;
   SpecialPoint *gp = &points[goalNode];
   goalCost = cost(-1, gp->noise, gp->height, link->dist, link->slope);
   closed.setSize(points.size());
   closed.zero();
   visited = blocked;
   open.count = 0;
   open.nodeCount = 0;
   open.push(0, -1, startCell, 0.0f, goalCost, startNode);
   bool found = true;
   int cur;
   while (true)
   {
      if (!open.pop(&cur))
      {
         found = false;
         break;
      }
      NavSearchNode *sn = &open.nodes[cur];
      if (sn->node == -1)
      {
         int bit = sn->pos.y * 0xc0 + sn->pos.x;
         if (!visited.test(bit))
         {
            visited.set(bit);
            expandCell(cur);
         }
      }
      else
      {
         if (sn->node == goalNode)
            break;
         if (!closed.test(sn->node))
         {
            closed.set(sn->node);
            expandNode(cur);
         }
      }
   }
   Vector<Point2F> *path = 0;
   if (found)
   {
      path = new Vector<Point2F>(5);
      Point2F last = *from;
      Point2F lastDir(0.0f, 0.0f);
      while (cur != -1)
      {
         NavSearchNode *sn = &open.nodes[cur];
         Point2F p;
         if (sn->node == -1)
            p = cellToWorld(sn->pos);
         else
            p = points[sn->node].pos;
         Point2F d(p.x - last.x, p.y - last.y);
         float dx = d.x - lastDir.x;
         if (dx <= 0.0f) dx = -dx;
         float dy = d.y - lastDir.y;
         if (dy <= 0.0f) dy = -dy;
         if (dx >= 0.01f || dy >= 0.01f)
         {
            path->increment();
            memmove(&(*path)[1], &(*path)[0], (path->size() - 1) * sizeof(Point2F));
            (*path)[0] = last;
            lastDir = d;
         }
         last = p;
         cur = sn->prev;
      }
   }
   removeNode(goalNode);
   removeNode(startNode);
   searchTime += 0;
   searchCount++;
   Console->printf("search time = %d~, avg = %d~, space = %4.1f%%", 0, searchTime / searchCount, (double)((float)open.nodeCount * 6.103515625e-05f * 100.0f));
   return path;
}

// 0x484edc (GUESS 0.4): expand a search entry that is a graph node: the (up to four) neighbouring cells of the node, then the node's edges
void Navigation::expandNode(int entry)
{
   NavSearchNode *sn = &open.nodes[entry];
   float g = sn->g;
   int dir = sn->dir;
   SpecialPoint *sp = &points[sn->node];
   Point2I cell;
   worldToCell(sp->pos, &cell);
   if (dir != 8)
   {
      Point2I c(cell.x, cell.y);
      NavCell *nc = cellOf(this, c);
      open.push(0, entry, c, cellDistance(&c, &goalCell), cost(-1, nc->roughness, nc->maxHeight, sp->link8->dist, sp->link8->slope) + g, -1);
   }
   if (dir != 2)
   {
      Point2I c(cell.x, cell.y + 1);
      NavCell *nc = cellOf(this, c);
      open.push(0, entry, c, cellDistance(&c, &goalCell), cost(-1, nc->roughness, nc->maxHeight, sp->link2->dist, sp->link2->slope) + g, -1);
   }
   if (dir != 4)
   {
      Point2I c(cell.x + 1, cell.y + 1);
      NavCell *nc = cellOf(this, c);
      open.push(0, entry, c, cellDistance(&c, &goalCell), cost(-1, nc->roughness, nc->maxHeight, sp->link4->dist, sp->link4->slope) + g, -1);
   }
   if (dir != 6)
   {
      Point2I c(cell.x + 1, cell.y);
      NavCell *nc = cellOf(this, c);
      open.push(0, entry, c, cellDistance(&c, &goalCell), cost(-1, nc->roughness, nc->maxHeight, sp->link6->dist, sp->link6->slope) + g, -1);
   }
   int prevNode = open.nodes[sn->prev].node;
   for (int i = 0; i < sp->edges.size(); i++)
   {
      NavEdge *e = sp->edges[i];
      int other = e->a;
      if (other != prevNode && prevNode != e->b)
      {
         if (other == sn->node)
            other = e->b;
         SpecialPoint *op = &points[other];
         open.push(0, entry, cell, pointDistance(&op->pos, &goalPos, op->type), cost(op->type, op->noise, op->height, e->length, e->slope) + g, other);
      }
   }
}

// 0x4852b8 (GUESS 0.4): squared distance of a cell from the straight line start-goal (lineA, lineB, lineC); *best keeps the smallest, *worst the largest
float Navigation::lineDistance(float *best, float *worst, Point2I *cell)
{
   Point2F p((float)cell->x, (float)cell->y);
   float d = lineA * p.x + lineB * p.y + lineC;
   Point2F f(p.x - d * lineA, p.y - d * lineB);
   float r = (p.x - f.x) * (p.x - f.x) + (p.y - f.y) * (p.y - f.y);
   if (r > *worst)
      *worst = r;
   else if (r < *best)
      *best = r;
   return r;
}

// 0x48536c (GUESS 0.4): expand a search entry that is a map cell: its eight neighbour cells (dir codes 1-8), then the graph nodes whose links reach the cell
void Navigation::expandCell(int entry)
{
   NavSearchNode *sn = &open.nodes[entry];
   Point2I *pos = &sn->pos;
   NavCell *me = cellOf(this, *pos);
   float g = sn->g;
   int dir = sn->dir;
   float best = 9999999.0f;
   float worst = 0.0f;
   Point2I p1(pos->x - 1, pos->y);
   float r1 = lineDistance(&best, &worst, &p1);
   Point2I p2(pos->x, pos->y + 1);
   float r2 = lineDistance(&best, &worst, &p2);
   Point2I p3(pos->x + 1, pos->y);
   float r3 = lineDistance(&best, &worst, &p3);
   Point2I p4(pos->x, pos->y - 1);
   float r4 = lineDistance(&best, &worst, &p4);
   Point2I p5(pos->x - 1, pos->y - 1);
   float r5 = lineDistance(&best, &worst, &p5);
   Point2I p6(pos->x - 1, pos->y + 1);
   float r6 = lineDistance(&best, &worst, &p6);
   Point2I p7(pos->x + 1, pos->y - 1);
   float r7 = lineDistance(&best, &worst, &p7);
   Point2I p8(pos->x + 1, pos->y + 1);
   float r8 = lineDistance(&best, &worst, &p8);
   float scale = 10.0f / (worst - best);
   if (dir != 5)
   {
      NavCell *nc = cellOf(this, p1);
      open.push(1, entry, p1, cellDistance(&p1, &goalCell) + (r1 - best) * scale, cost(-1, nc->roughness, nc->maxHeight, 256.0f, me->slope[0]) + g, -1);
   }
   if (dir != 7)
   {
      NavCell *nc = cellOf(this, p2);
      open.push(3, entry, p2, cellDistance(&p2, &goalCell) + (r2 - best) * scale, cost(-1, nc->roughness, nc->maxHeight, 256.0f, me->slope[2]) + g, -1);
   }
   if (dir != 1)
   {
      NavCell *nc = cellOf(this, p3);
      open.push(5, entry, p3, cellDistance(&p3, &goalCell) + (r3 - best) * scale, cost(-1, nc->roughness, nc->maxHeight, 256.0f, nc->slope[0]) + g, -1);
   }
   if (dir != 3)
   {
      NavCell *nc = cellOf(this, p4);
      open.push(7, entry, p4, cellDistance(&p4, &goalCell) + (r4 - best) * scale, cost(-1, nc->roughness, nc->maxHeight, 256.0f, nc->slope[2]) + g, -1);
   }
   if (dir != 2)
   {
      NavCell *nc = cellOf(this, p5);
      open.push(6, entry, p5, cellDistance(&p5, &goalCell) + (r5 - best) * scale, cost(-1, nc->roughness, nc->maxHeight, 362.0f, nc->slope[1]) + g, -1);
   }
   if (dir != 4)
   {
      NavCell *nc = cellOf(this, p6);
      open.push(8, entry, p6, cellDistance(&p6, &goalCell) + (r6 - best) * scale, cost(-1, nc->roughness, nc->maxHeight, 362.0f, nc->slope[3]) + g, -1);
   }
   if (dir != 6)
   {
      NavCell *nc = cellOf(this, p7);
      open.push(2, entry, p7, cellDistance(&p7, &goalCell) + (r7 - best) * scale, cost(-1, nc->roughness, nc->maxHeight, 362.0f, me->slope[1]) + g, -1);
   }
   if (dir != 8)
   {
      NavCell *nc = cellOf(this, p8);
      open.push(4, entry, p8, cellDistance(&p8, &goalCell) + (r8 - best) * scale, cost(-1, nc->roughness, nc->maxHeight, 362.0f, me->slope[3]) + g, -1);
   }
   if (me->links)
   {
      int prevNode = open.nodes[sn->prev].node;
      int cellIdx = (pos->y >> 6) * 3 + (pos->x >> 6);
      for (int i = 0; i < me->links->size(); i++)
      {
         NavLink *link = (*me->links)[i];
         int id = link->node;
         if (id != prevNode && link->cell == cellIdx)
         {
            SpecialPoint *sp = &points[id];
            float extra = 0.0f;
            if (id == goalNode)
               extra = -goalCost;
            open.push(link->dir, entry, *pos, pointDistance(&sp->pos, &goalPos, sp->type), extra + g + cost(sp->type, sp->noise, sp->height, link->dist, link->slope), link->node);
         }
      }
   }
}

// 0x485cec
Navigation::Navigation()
{
   id = 0x267;
   built = false;
   searchTime = 0;
   searchCount = 0;
   NavOpenList *q = &open;
   q->nodeCount = q->count = 0;
}

// 0x485db4
bool Navigation::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimMessageEventType:
         if (static_cast<const SimMessageEvent *>(event)->message == 0x443)
            build();
         break;
      default:
         return false;
   }
   return true;
}

// 0x485dd8
bool Navigation::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      case 0x442:
      {
         NavPathQuery *q = static_cast<NavPathQuery *>(query);
         cost = q->cost;
         q->path = search(&q->from, &q->to);
         return q->path != 0;
      }
   }
   return false;
}

// 0x485e14 (GUESS 0.4): link the node to the cell it lies in (dir = which corner of the cell, 8/2/4/6); the link keeps the distance and slope from the cell corner
NavLink *Navigation::addLink(int dir, int node, Point2I *cell)
{
   SpecialPoint *sp = &points[node];
   NavCell *nc = &cells[wrap64(cell->y) * 0x40 + wrap64(cell->x)];
   NavLink *link = new NavLink;
   link->node = node;
   link->cell = (short)((cell->y >> 6) * 3 + (cell->x >> 6));
   Point2F corner;
   corner = cellToWorld(*cell);
   link->dist = dist2(sp->pos, corner);
   if (link->dist > 0.00001f)
      link->slope = NAVABS(sp->height - nc->maxHeight) / link->dist;
   else
      link->slope = 0.0f;
   link->dir = dir;
   if (!nc->links)
      nc->links = new VectorPtr<NavLink *>;
   nc->links->push_back(link);
   return link;
}

// 0x485fe8 (GUESS 0.4): an edge between two nodes
void Navigation::addEdge(int a, int b)
{
   SpecialPoint *pa = &points[a];
   SpecialPoint *pb = &points[b];
   NavEdge *e = new NavEdge;
   float len = dist2(pa->pos, pb->pos);
   e->length = len;
   if (len > 0.00001f)
      e->slope = NAVABS(pa->height - pb->height) / e->length;
   else
      e->slope = 0.0f;
   e->a = a;
   e->b = b;
   pa->edges.push_back(e);
   pb->edges.push_back(e);
}

// 0x486114 (GUESS 0.4): the node linked to this cell that is nearest to p (squared distance, only below *bestD)
void Navigation::nearest(Point2F *p, Point2I *cell, float *bestD, int *bestNode)
{
   NavCell *nc = &cells[wrap64(cell->y) * 0x40 + wrap64(cell->x)];
   if (nc->links)
   {
      int idx = (cell->y >> 6) * 3 + (cell->x >> 6);
      VectorPtr<NavLink *> *l = nc->links;
      for (int i = 0; i < l->size(); i++)
      {
         if ((*l)[i]->cell == idx)
         {
            int id = (*l)[i]->node;
            Point2F *q = &points[id].pos;
            float d = (p->x - q->x) * (p->x - q->x) + (p->y - q->y) * (p->y - q->y);
            if (d < *bestD)
            {
               *bestD = d;
               *bestNode = id;
            }
         }
      }
   }
}

// 0x486210 (GUESS 0.4): add a node (a way point) at a position and link it into the grid; link = -2: join it to the nearest node of the four cells around it,
// -1: no edge, otherwise the node to join; returns the node index (an existing node within 1e-5 of the position is reused)
int Navigation::addNode(int linkTo, int type, Point2F p)
{
   if (!built)
      return -1;
   Point2I cell;
   worldToCell(p, &cell);
   NavCell *nc = cellOf(this, cell);
   if (nc->links)
   {
      for (int i = 0; i < nc->links->size(); i++)
      {
         int id = (*nc->links)[i]->node;
         SpecialPoint *sp = &points[id];
         bool same = nearEq(p.x, sp->pos.x) && nearEq(p.y, sp->pos.y);
         if (same)
            return (*nc->links)[i]->node;
      }
   }
   CollisionSurface surf;
   terrain->getSurfaceInfo(p, &surf);
   int id = points.size();
   points.increment();
   SpecialPoint *sp = new (&points[id]) SpecialPoint;
   sp->type = type;
   sp->pos.x = p.x;
   sp->pos.y = p.y;
   sp->height = surf.position.z;
   int nx = ((int)p.x + 0x200) % 0x100;
   int ny = ((int)p.y + 0x200) % 0x100;
   sp->noise = (float)(2.0 / 255.0 * (double)noise[ny * 0x100 + nx]);
   if (linkTo == -2)
   {
      int best = -1;
      float bestD = 1000000.0f;
      nearest(&p, &cell, &bestD, &best);
      Point2I c1(cell.x, cell.y + 1);
      nearest(&p, &c1, &bestD, &best);
      Point2I c2(cell.x + 1, cell.y + 1);
      nearest(&p, &c2, &bestD, &best);
      Point2I c3(cell.x + 1, cell.y);
      nearest(&p, &c3, &bestD, &best);
      if (best != -1)
         addEdge(id, best);
   }
   else if (linkTo != -1)
      addEdge(id, linkTo);
   sp->link8 = addLink(8, id, &cell);
   Point2I d1(cell.x, cell.y + 1);
   sp->link2 = addLink(2, id, &d1);
   Point2I d2(cell.x + 1, cell.y + 1);
   sp->link4 = addLink(4, id, &d2);
   Point2I d3(cell.x + 1, cell.y);
   sp->link6 = addLink(6, id, &d3);
   return id;
}

// 0x4866d4 (GUESS 0.4)
void Navigation::unlinkCell(int node, Point2I *cell)
{
   NavCell *nc = &cells[wrap64(cell->y) * 0x40 + wrap64(cell->x)];
   if (nc->links)
   {
      VectorPtr<NavLink *> *l = nc->links;
      NavLink **it = l->begin();
      while (it < l->end())
      {
         if ((*it)->node == node)
            l->erase(it);
         else
            it++;
      }
   }
}

// 0x486788 (GUESS 0.4)
void Navigation::unlinkEdge(int node, int other)
{
   SpecialPoint *sp = &points[other];
   NavEdge **it = sp->edges.begin();
   while (it < sp->edges.end())
   {
      if (node == (*it)->a || node == (*it)->b)
         sp->edges.erase(it);
      else
         it++;
   }
}

// 0x486818 (GUESS 0.4): remove a node: unlink it from its four cells and its edges (the last node moves into its place)
void Navigation::removeNode(int node)
{
   SpecialPoint *sp = &points[node];
   Point2I cell;
   worldToCell(sp->pos, &cell);
   unlinkCell(node, &cell);
   delete sp->link8;
   Point2I c1 = Point2I(cell.x, cell.y + 1);
   unlinkCell(node, &c1);
   delete sp->link2;
   int ny = cell.y + 1;
   Point2I c2 = Point2I(cell.x + 1, ny);
   unlinkCell(node, &c2);
   delete sp->link4;
   Point2I c3 = Point2I(cell.x + 1, cell.y);
   unlinkCell(node, &c3);
   delete sp->link6;
   while (sp->edges.size() != 0)
   {
      int last = sp->edges.size() - 1;
      if (node == sp->edges[last]->a)
         unlinkEdge(node, sp->edges[last]->b);
      else
         unlinkEdge(node, sp->edges[last]->a);
      delete sp->edges[last];
      sp->edges.erase(sp->edges.begin() + sp->edges.size() - 1);
   }
   if (node != points.size() - 1)
   {
      int last = points.size() - 1;
      points[node] = points[last];
      sp->link8->node = node;
      sp->link2->node = node;
      sp->link4->node = node;
      sp->link6->node = node;
      for (int i = 0; i < sp->edges.size(); i++)
      {
         if (sp->edges[i]->a == last)
            sp->edges[i]->a = node;
         else
            sp->edges[i]->b = node;
      }
   }
   sp->edges.~VectorPtr<NavEdge *>();
   points.decrement();
}

// 0x486b04
Navigation::~Navigation()
{
   while (points.size() != 0)
      removeNode(points.size() - 1);
   for (int i = 0; i < 0x1000; i++)
      delete cells[i].links;
}

// 0x486bb0 (GUESS 0.4): mark the cells of a rectangle as blocked
void Navigation::blockRect(Point2F *a, Point2F *b)
{
   Point2I ca, cb;
   worldToCell(*a, &ca);
   worldToCell(*b, &cb);
   for (int y = ca.y; y <= cb.y; y++)
      for (int x = ca.x; x <= cb.x; x++)
         blocked.set(y * 0xc0 + x);
}

// 0x486c18 (GUESS 0.4; "nav build time = %d cycles" is printed from it): build the navigation graph from the terrain; run on message 0x443
void Navigation::build()
{
   terrain = dynamic_cast<SimTerrain *>(manager->findObject(8));
   if (terrain)
   {
      Point2I origin(0, 0);
      GridBlock *block = terrain->getGridFile()->getBlock(origin);
      for (int i = 0; i < 0x1000; i++)
      {
         cells[i].maxHeight = 0.0f;
         cells[i].roughness = 0.0f;
         if (cells[i].links)
            delete cells[i].links;
         cells[i].links = 0;
      }
      for (int y = 0; y < 0x100; y++)
      {
         for (int x = 0; x < 0x100; x++)
         {
            Point2I pt(x, y);
            float h = block->getHeight(0, pt)->height;
            NavCell *c = &cells[(y >> 2) * 0x40 + (x >> 2)];
            if (c->maxHeight < h)
               c->maxHeight = h;
         }
      }
      float k1 = 0.00390625f;
      float k2 = 0.002762431f;
      for (int y = 0; y < 0x40; y++)
      {
         for (int x = 0; x < 0x40; x++)
         {
            NavCell *c = &cells[wrap64(y) * 0x40 + wrap64(x)];
            float h0 = c->maxHeight;
            float s;
            s = (h0 - cells[wrap64(y) * 0x40 + wrap64(x - 1)].maxHeight) * k1;
            c->slope[0] = s > 0.0f ? s : -s;
            s = (h0 - cells[wrap64(y + 1) * 0x40 + wrap64(x - 1)].maxHeight) * k2;
            c->slope[1] = s > 0.0f ? s : -s;
            s = (h0 - cells[wrap64(y + 1) * 0x40 + wrap64(x)].maxHeight) * k1;
            c->slope[2] = s > 0.0f ? s : -s;
            s = (h0 - cells[wrap64(y + 1) * 0x40 + wrap64(x + 1)].maxHeight) * k2;
            c->slope[3] = s > 0.0f ? s : -s;
         }
      }
      makeNoise(block);
      blocked.setSize(0x9000);
      blocked.zero();
      built = true;
      buildTime = 0;
      Console->printf("nav build time = %d cycles", buildTime);
      points.setSize(0);
      int prev = -1;
      float total = 40.0f;
      float t = 0.0f;
      for (int i = 0; (float)i < total; i++)
      {
         float x = sin(t * 2.0f * 3.14159265358979) * 4096.0f;
         float y = cos(t * 2.0f * 3.14159265358979) * 4096.0f;
         Point2F p(x, y);
         prev = addNode(prev, 99, p);
         t = 1.0f / total + t;
      }
      int a[5][5];
      int b[5][5];
      for (int j = 0; j < 5; j++)
         for (int i = 0; i < 5; i++)
            a[i][j] = addNode(-1, 99, Point2F((float)(i * 0x10 + 0x40), (float)(j * 0x10 + 0x40)));
      for (int j = 0; j < 5; j++)
      {
         for (int i = 0; i < 5; i++)
         {
            if (i > 0) addEdge(a[i][j], a[i - 1][j]);
            if (i < 4) addEdge(a[i][j], a[i + 1][j]);
            if (j > 0) addEdge(a[i][j], a[i][j - 1]);
            if (j < 4) addEdge(a[i][j], a[i][j + 1]);
         }
      }
      for (int j = 0; j < 5; j++)
         for (int i = 0; i < 5; i++)
            b[i][j] = addNode(-1, 99, Point2F((float)(i * 0x100 - 0x280), (float)(j * 0x100 - 0x280)));
      for (int j = 0; j < 5; j++)
      {
         for (int i = 0; i < 5; i++)
         {
            if (i > 0) addEdge(b[i][j], b[i - 1][j]);
            if (i < 4) addEdge(b[i][j], b[i + 1][j]);
            if (j > 0) addEdge(b[i][j], b[i][j - 1]);
            if (j < 4) addEdge(b[i][j], b[i][j + 1]);
         }
      }
      for (int n = 0x19; n < 0x23; n++)
         removeNode(n);
      Point2F lo(-24575.0f, -4096.0f);
      Point2F hi(-8192.0f, 4096.0f);
      blockRect(&lo, &hi);
   }
}

// 0x487380 (GUESS 0.3): from the 256x256 heights: for every row and column the fractional position between the local extremes (grad.x along x, grad.y along y),
// the roughness sum per cell (the product, 1/16 each) and the noise table (the product as a byte)
void Navigation::makeNoise(GridBlock *block)
{
   float h[256 * 256];
   Point2F grad[256 * 256];
   for (int y = 0; y < 0x100; y++)
   {
      for (int x = 0; x < 0x100; x++)
      {
         Point2I pt(x, y);
         h[y * 0x100 + x] = block->getHeight(0, pt)->height;
      }
   }
   for (int y = 0; y < 0x100; y++)
   {
      float prev = h[y * 0x100 + 255];
      bool up = false;
      bool down = false;
      int start = 0;
      for (int x = 0; x < 0x100; x++)
      {
         grad[y * 0x100 + x].x = 0.0f;
         float next;
         if (x == 0xff)
            next = h[y * 0x100];
         else
            next = h[y * 0x100 + x + 1];
         float cur = h[y * 0x100 + x];
         if (!up && !down)
         {
            if (prev <= cur)
            {
               if (prev < cur)
               {
                  down = false;
                  up = true;
               }
            }
            else
            {
               down = true;
               up = false;
            }
         }
         if (!up || (cur <= next && x != 0xff))
         {
            if (down && (cur < next || x == 0xff))
            {
               for (; start <= x; start++)
                  grad[y * 0x100 + start].x = (h[y * 0x100 + start] - cur) / (prev - cur);
               start = x + 1;
               up = true;
               down = false;
               prev = cur;
            }
         }
         else
         {
            for (; start <= x; start++)
               grad[y * 0x100 + start].x = (h[y * 0x100 + start] - prev) / (cur - prev);
            start = x + 1;
            up = false;
            down = true;
            prev = cur;
         }
      }
   }
   for (int x = 0; x < 0x100; x++)
   {
      float prev = h[0xff * 0x100 + x];
      bool up = false;
      bool down = false;
      int start = 0;
      for (int y = 0; y < 0x100; y++)
      {
         grad[y * 0x100 + x].y = 0.0f;
         float next;
         if (y == 0xff)
            next = h[x];
         else
            next = h[(y + 1) * 0x100 + x];
         float cur = h[y * 0x100 + x];
         if (!up && !down)
         {
            if (prev <= cur)
            {
               if (prev < cur)
               {
                  down = false;
                  up = true;
               }
            }
            else
            {
               down = true;
               up = false;
            }
         }
         if (!up || (cur <= next && y != 0xff))
         {
            if (down && (cur < next || y == 0xff))
            {
               for (; start <= y; start++)
                  grad[start * 0x100 + x].y = (h[start * 0x100 + x] - cur) / (prev - cur);
               start = y + 1;
               up = true;
               down = false;
               prev = cur;
            }
         }
         else
         {
            for (; start <= y; start++)
               grad[start * 0x100 + x].y = (h[start * 0x100 + x] - prev) / (cur - prev);
            start = y + 1;
            up = false;
            down = true;
            prev = cur;
         }
      }
   }
   for (int i = 0; i < 0x1000; i++)
      cells[i].roughness = 0.0f;
   for (int y = 0; y < 0x100; y++)
   {
      for (int x = 0; x < 0x100; x++)
      {
         NavCell *c = &cells[(y >> 2) * 0x40 + (x >> 2)];
         c->roughness = grad[y * 0x100 + x].y * grad[y * 0x100 + x].x * 0.0625f + c->roughness;
      }
   }
   for (int i = 0; i < 0x10000; i++)
   {
      float v = grad[i].y * grad[i].x;
      noise[i] = (unsigned char)(int)(v * 255.0f);
   }
}

// 0x487df0 (GUESS 0.3): put an object at one of the drop points of a group (round robin when the group is an ESDropPointGroup, else by the tick count):
// ask the drop point for its transform (query 0x401), lift it above the terrain if need be, look straight down for a collision at the spot and
// try the next drop point when something is there; then post the transform to the object (event 0x405)
// 2026-12-02 (147th; strict try_func.py: DIFF 45.1%, ours 808 B against 916 B). First differences to work from, all read in retail:
// (1) XT-MISMATCH: the dynamic_cast source type is SimSet (type descriptor 0x4024d0), so the parameter is a SimSet *, not a SimGroup *;
// (2) the ESDropPointGroup case comes first (`if (dp) { ... } else` the tick count), reads size() through dp and keeps `start` in a stack slot;
// (3) the frame is 0x1f0 against our 0x170 (0x80 more: by-value temporaries we do not have);
// (4) 0x487f25-0x487f2e: the answer of processQuery is tested (`test al, al`) and nothing uses the test: an `if` whose body is not in the
//     release build (an assert or a warning; EXCHANGE_NOTES N-073: a member that does not answer leaves query.tmat unset, the lab's R-064 fault).
bool placeAtDropPoint(NavDropTarget *obj, SimGroup *group, SimManager *mgr)
{
   if (group->size() == 0)
      return false;
   unsigned start;
   ESDropPointGroup *dp = dynamic_cast<ESDropPointGroup *>(group);
   if (!dp)
      start = GetTickCount() % group->size();
   else
   {
      start = dp->lastIndex;
      if ((int)start >= group->size())
         start = 0;
      dp->lastIndex = (int)(start + 1) % group->size();
   }
   float up = obj->shape->up;
   float below = up - obj->shape->down;
   float down = obj->shape->down;
   SimContainer *container = (SimContainer *)mgr->findObject(7);
   SimTerrain *terr = (SimTerrain *)mgr->findObject(8);
   TMat3F best;
   unsigned i = start;
   while (true)
   {
      SimObject *dropPoint = (*group)[i];
      SimObjectTransformQuery query;
      dropPoint->processQuery(&query);
      if (terr)
      {
         Point2F pos(query.tmat.p.x, query.tmat.p.y);
         CollisionSurface surf;
         if (terr->getSurfaceInfo(pos, &surf))
         {
            if (surf.position.z < query.tmat.p.z + down + up && query.tmat.p.z + below < surf.position.z)
               query.tmat.p.z = (surf.position.z - below) + 0.01f;
         }
      }
      SimContainerQuery cq;
      cq.id = 0;
      cq.mask = 0x1c200;
      cq.box.fMin.set(query.tmat.p.x, query.tmat.p.y, query.tmat.p.z + 200.0f);
      cq.box.fMax.set(query.tmat.p.x, query.tmat.p.y, query.tmat.p.z - 0.0f);
      SimCollisionInfoList list;
      if (!container->findLOS(cq, &list, SimCollisionImageQuery::Normal))
      {
         best = query.tmat;
         break;
      }
      i = (int)(i + 1) % group->size();
      if (i == start)
      {
         best = query.tmat;
         break;
      }
   }
   SimObjectTransformEvent ev(best);
   obj->processEvent(&ev);
   return true;
}

// the drop point group (retail 0x488184-0x4882f0)
IMPLEMENT_PERSISTENT_TAG(ESDropPointGroup, FOURCC('E', 'S', 'D', 'P'));

// 0x48818c
Persistent::Base::Error ESDropPointGroup::read(StreamIO &sio, int a, int b)
{
   return SimGroup::read(sio, a, b);
}

// 0x4881b0
Persistent::Base::Error ESDropPointGroup::write(StreamIO &sio, int a, int b)
{
   return SimGroup::write(sio, a, b);
}
