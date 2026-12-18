#pragma once

#include "../../Core/View.h"
#include "../../Core/ResizeObserver.h"
#include "ListViewItem.h"
#include "TextListViewItem.h"
#include <list>

namespace web
{
	class TextLabel;
	class ListViewHeader;
	class ListViewHeaderSplitter;
	class ListViewBody;
	class Menu;
	class Scrollbar;
	class ScrollbarCorner;

	enum class ScrollToHint
	{
		ensureVisible,
		positionAtTop,
		positionAtBottom,
		positionAtCenter
	};

	enum class SelectionMode
	{
		single,
		extended // Ctrl+click toggles, Shift+click selects a range, Ctrl+A selects all
	};

	class ListView : public View
	{
	public:
		ListView();
		~ListView();

		void clearList();

		int addColumn(std::string name, double width, bool expanding = false);
		void setColumnVisible(size_t index, bool visible);

		void setTreeToggleIcons(std::string collapsedIcon, std::string expandedIcon) { treeToggleCollapsedIcon = std::move(collapsedIcon); treeToggleExpandedIcon = std::move(expandedIcon); }

		std::vector<std::string> columnNames() const;

		ListViewItem* rootItem() { return root.get(); }
		const ListViewItem* rootItem() const { return root.get(); }
		std::vector<ListViewItem*> selectedItems();
		ListViewItem* selectedItem();
		ListViewItem* focusedItem() { return curFocusItem; }

		void setAlternatingRowColors(bool enable);
		void setItemsSelectable(bool enable);
		void setSelectionMode(SelectionMode mode);

		void scrollToItem(ListViewItem* item, ScrollToHint hint = ScrollToHint::ensureVisible);

		ListViewItem* findItem(const std::string& id, const bool recursive = false, ListViewItem* item = nullptr) const;

		double scrollTop() const;
		double scrollPage() const;
		double scrollMax() const;
		void setScrollTop(double y);

		void selectItem(ListViewItem* item);
		void selectItems(std::vector<ListViewItem*> items);
		void focusItem(ListViewItem* item);

		std::function<void(ListViewItem*)> activated;
		std::function<void(ListViewItem*)> clicked;
		std::function<void(ListViewItem*)> doubleClicked;
		std::function<void(ListViewItem*, Menu*)> onContextMenu;
		std::function<void(ListViewItem*)> collapsed;
		std::function<void(ListViewItem*)> expanded;
		std::function<void()> selectionChanged;
		std::function<void()> scroll;
		std::function<void()> deleteRequested; // Delete key pressed while at least one item is selected

		bool setFocus() override;

	private:
		void setupUi();
		void onColumnsUpdated();
		void onBodyClick(Event* event);
		void onEmptyAreaClick(Event* event);
		void onBodyScroll(Event* event);
		void onBodyFocus(Event* event);
		void onBodyBlur(Event* event);
		void onBodyKeyDown(Event* event);
		void onItemClick(ListViewItem* item, Event* event);
		void onItemContextMenu(ListViewItem* item, Event* event);
		void onBodyContextMenu(Event* event);
		void onEmptyAreaContextMenu(Event* event);
		void showContextMenu(ListViewItem* item, double clientX, double clientY);
		bool containsItem(const ListViewItem* item) const;
		void onItemAttached(ListViewItem* item);
		void onItemDetached(ListViewItem* item);
		void openItem(ListViewItem* item);
		void closeItem(ListViewItem* item);
		void createItemView(ListViewItem* item);
		void onColumnViewChanged(ListViewItemView* itemview, size_t index);
		void updateScrollbars();
		void onScrollbarScroll();
		void onResize(std::vector<ResizeObserverEntry> entries);
		void navigateToItem(ListViewItem* item, Event* event);
		void toggleItem(ListViewItem* item);
		void selectRange(ListViewItem* from, ListViewItem* to, bool addToSelection);
		void setSelection(std::vector<ListViewItem*> items);
		void deselectChildren(ListViewItem* item, bool includeItem);
		bool isVisibleSelectableRow(const ListViewItem* item) const;

		std::shared_ptr<ListViewHeader> header;
		std::shared_ptr<ListViewBody> body;
		std::unique_ptr<ListViewItem> root;
		std::vector<ListViewItem*> curSelectedItems;
		ListViewItem* curFocusItem = nullptr;
		ListViewItem* anchorItem = nullptr; // where a Shift range starts
		SelectionMode selectionMode = SelectionMode::single;
		std::shared_ptr<Scrollbar> scrollVert;
		std::shared_ptr<Scrollbar> scrollHorz;
		std::shared_ptr<ScrollbarCorner> scrollCorner;
		ResizeObserver resizeObserver;
		bool itemsSelectable = true;
		size_t detachCount = 0; // bumped on every detach so click handlers can detect removed items
		std::string treeToggleCollapsedIcon; // empty = fall back to a plain text glyph
		std::string treeToggleExpandedIcon;

		friend class ListViewItem;
		friend class ListViewItemView;
	};
}
