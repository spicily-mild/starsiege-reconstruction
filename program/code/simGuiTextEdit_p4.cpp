// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextList, part p4 of simGuiTextEdit.cpp: retail 0x4e3504-0x4e3983 (getNumEntries, the
// insert / add / remove functions, selection accessors). 0x4e3984 (becomeFirstResponder) is the swapped twin GuiTextList_4e3984.cpp.
// Names are GUESSES (0.3) unless guiTextEdit_p.h says; the entry functions are Vector::push_front/push_back/pop_front/pop_back of Tribes tVector.h.
#include <string.h>
#include "guiTextEdit_p.h"

namespace SimGui
{

// 0x4e3504
int GuiTextList::getNumEntries()
{
   return textList.size();
}

// 0x4e350c: at the front, the text from the tag dictionary
void GuiTextList::insertEntry(int stdTag)
{
   Entry entry = createEntry(stdTag, 0);
   if (noDuplicates && -1 < findEntry(entry.text))
   {
      vfunc_68(entry);
      return;
   }
   textList.push_front(entry);
   updateSize();
}

// 0x4e359c: at the front, a text
void GuiTextList::insertEntry(const char *text)
{
   Entry entry = createEntry(0, text);
   if (noDuplicates && -1 < findEntry(entry.text))
   {
      vfunc_68(entry);
      return;
   }
   textList.push_front(entry);
   updateSize();
}

// 0x4e3630: at the end, the text from the tag dictionary
void GuiTextList::addEntry(int stdTag)
{
   Entry entry = createEntry(stdTag, 0);
   if (noDuplicates && -1 < findEntry(entry.text))
   {
      vfunc_68(entry);
      return;
   }
   textList.push_back(entry);
   updateSize();
}

// 0x4e36b0: at the end, a text
void GuiTextList::addEntry(const char *text)
{
   Entry entry = createEntry(0, text);
   if (noDuplicates && -1 < findEntry(entry.text))
   {
      vfunc_68(entry);
      return;
   }
   textList.push_back(entry);
   updateSize();
}

// 0x4e3730
void GuiTextList::removeFirst()
{
   if (textList.size() != 0)
   {
      Entry entry = textList[0];
      vfunc_68(entry);
      textList.pop_front();
      if (selectedRow >= textList.size())
         setSelected(-1);
      updateSize();
   }
}

// 0x4e37bc
void GuiTextList::removeLast()
{
   if (textList.size() != 0)
   {
      Entry entry = textList.last();
      vfunc_68(entry);
      textList.pop_back();
      if (selectedRow >= textList.size())
         setSelected(-1);
      updateSize();
   }
}

// 0x4e3838
void GuiTextList::setSelected(int index)
{
   if (-1 <= index && index < textList.size())
   {
      selectedRow = index;
      const char *selText = getSelectedText();
      if (selText)
      {
         setVariable(selText);
         if (enumerate)
            onAction();
      }
      setUpdate();
   }
}

// 0x4e3884
int GuiTextList::getSelectedIndex()
{
   return selectedRow;
}

// 0x4e388c
const char *GuiTextList::getSelectedText()
{
   int row = selectedRow;
   if (row == -1 || row >= getNumEntries())
      return NULL;
   return textList[selectedRow].text;
}

// 0x4e38c4
int GuiTextList::getSelectedTag()
{
   if (selectedRow == -1)
      return 0;
   return textList[selectedRow].stdTag;
}

// 0x4e38e0
void GuiTextList::removeSelected()
{
   if (selectedRow >= 0 && selectedRow < textList.size())
   {
      Entry entry = textList[selectedRow];
      vfunc_68(entry);
      textList.erase(selectedRow);
      setSelected(-1);
      updateSize();
   }
}

};
