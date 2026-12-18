
#include "WebCPP/Controls/ListView/ListView.h"
#include "WebCPP/Controls/ListView/ListViewItem.h"
#include "WebCPP/Controls/ListView/ListViewHeader.h"
#include "WebCPP/Controls/ListView/ListViewBody.h"
#include "WebCPP/Controls/ListView/RootListViewItem.h"
#include "WebCPP/Controls/TextLabel/TextLabel.h"
#include "WebCPP/Controls/ImageBox/ImageBox.h"
#include "WebCPP/Controls/Scrollbar/Scrollbar.h"
#include "WebCPP/Controls/Menu/Menu.h"
#include <algorithm>

namespace web
{
	ListView::ListView() : View("listview-view")
	{
		setupUi();
		root.reset(new RootListViewItem(this));
	}

	ListView::~ListView()
	{
		root.reset();
	}

	void ListView::setupUi()
	{
		body = std::make_shared<ListViewBody>();
		body->element->setTabIndex(0);
		header = std::make_shared<ListViewHeader>();
		header->addClass("listview-header");
		header->addClass("listview-body");
		scrollVert = std::make_shared<Scrollbar>(ScrollbarDirection::vertical);
		scrollVert->addClass("listview-scrollvert");
		scrollHorz = std::make_shared<Scrollbar>(ScrollbarDirection::horizontal);
		scrollHorz->addClass("listview-scrollhorz");
		scrollCorner = std::make_shared<ScrollbarCorner>();
		scrollCorner->addClass("listview-scrollcorner");
		header->columnsUpdated = std::bind_front(&ListView::onColumnsUpdated, this);
		body->element->addEventListener("click", std::bind_front(&ListView::onBodyClick, this));
		body->element->addEventListener("scroll", std::bind_front(&ListView::onBodyScroll, this));
		body->element->addEventListener("focus", std::bind_front(&ListView::onBodyFocus, this));
		body->element->addEventListener("blur", std::bind_front(&ListView::onBodyBlur, this));
		body->element->addEventListener("keydown", std::bind_front(&ListView::onBodyKeyDown, this));
		body->element->addEventListener("contextmenu", std::bind_front(&ListView::onBodyContextMenu, this));
		element->addEventListener("click", std::bind_front(&ListView::onEmptyAreaClick, this));
		element->addEventListener("contextmenu", std::bind_front(&ListView::onEmptyAreaContextMenu, this));
		scrollVert->scroll = std::bind_front(&ListView::onScrollbarScroll, this);
		scrollHorz->scroll = std::bind_front(&ListView::onScrollbarScroll, this);

		auto layout = createGridLayout();
		layout->setColumns({ GridLayout::autoSize, GridLayout::minContentSize });
		layout->setRows({ GridLayout::autoSize, GridLayout::autoSize, GridLayout::freeSpace, GridLayout::minContentSize });
		layout->addView(header, 1, 1);
		layout->addView(body, 1, 2);
		layout->addView(scrollVert, 2, 1, 1, 3);
		layout->addView(scrollHorz, 1, 4);
		layout->addView(scrollCorner, 2, 4);

		body->addClass("uses-scrollbar");

		resizeObserver.onResize = std::bind_front(&ListView::onResize, this);
		resizeObserver.observe(body->element.get());
	}

	void ListView::onColumnsUpdated()
	{
		body->updateColumns(header.get());
		updateScrollbars();
	}

	void ListView::onResize(std::vector<ResizeObserverEntry> entries)
	{
		updateScrollbars();
	}

	void ListView::onBodyFocus(Event* event)
	{
		addClass("focused");
		if (!focusedItem())
			focusItem(curSelectedItems.empty() ? nullptr : curSelectedItems.front());
	}

	void ListView::onBodyBlur(Event* event)
	{
		removeClass("focused");
	}

	void ListView::onBodyKeyDown(Event* event)
	{
		int keyCode = event->handle["keyCode"].as<int>();
		bool processed = true;
		if (keyCode == 13) // Enter
		{
			if (focusedItem())
			{
				if (doubleClicked)
					doubleClicked(focusedItem());
				if (activated)
					activated(focusedItem());
			}
		}
		else if (keyCode == 46) // Delete
		{
			if (deleteRequested && !selectedItems().empty())
				deleteRequested();
			else
				processed = false;
		}
		else if (keyCode == 33) // Page up
		{
			ListViewItem* item = focusedItem();
			if (item && item->view)
			{
				double pageHeight = body->element->clientHeight();
				double offsetHeight = item->view->element->offsetHeight();
				if (offsetHeight >= 1)
				{
					int itemsPerPage = (int)(pageHeight / offsetHeight);
					for (int i = 0; i < itemsPerPage; i++)
					{
						ListViewItem* prev = item->prevOpenItem();
						if (prev)
							item = prev;
						else
							break;
					}

					while (item && !item->isSelectable())
						item = item->prevOpenItem();
					if (item)
					{
						navigateToItem(item, event);
					}
				}
			}
		}
		else if (keyCode == 34) // Page down
		{
			ListViewItem* item = focusedItem();
			if (item && item->view)
			{
				double pageHeight = body->element->clientHeight();
				double offsetHeight = item->view->element->offsetHeight();
				if (offsetHeight >= 1)
				{
					int itemsPerPage = (int)(pageHeight / offsetHeight);
					for (int i = 0; i < itemsPerPage; i++)
					{
						ListViewItem* next = item->nextOpenItem();
						if (next)
							item = next;
						else
							break;
					}

					while (item && !item->isSelectable())
						item = item->nextOpenItem();
					if (item)
					{
						navigateToItem(item, event);
					}
				}
			}
		}
		else if (keyCode == 35) // End
		{
			ListViewItem* item = rootItem()->lastChild();
			while (item && item->lastChild())
				item = item->lastChild();
			while (item && !item->isSelectable())
				item = item->prevOpenItem();
			if (item)
			{
				navigateToItem(item, event);
			}
		}
		else if (keyCode == 36) // Home
		{
			ListViewItem* item = rootItem()->firstChild();
			while (item && !item->isSelectable())
				item = item->nextOpenItem();
			if (item)
			{
				navigateToItem(item, event);
			}
		}
		else if (keyCode == 38) // Arrow up
		{
			ListViewItem* item = focusedItem() ? focusedItem()->prevOpenItem() : nullptr;
			while (item && !item->isSelectable())
				item = item->prevOpenItem();
			if (item)
			{
				navigateToItem(item, event);
			}
		}
		else if (keyCode == 40) // Arrow down
		{
			ListViewItem* item = focusedItem() ? focusedItem()->nextOpenItem() : nullptr;
			while (item && !item->isSelectable())
				item = item->nextOpenItem();
			if (item)
			{
				navigateToItem(item, event);
			}
		}
		else if (keyCode == 32 && selectionMode == SelectionMode::extended && (event->getCtrlKey() || event->getMetaKey())) // Ctrl+Space
		{
			if (focusedItem() && focusedItem()->isSelectable())
				toggleItem(focusedItem());
		}
		else if (keyCode == 65 && selectionMode == SelectionMode::extended && (event->getCtrlKey() || event->getMetaKey())) // Ctrl+A
		{
			std::vector<ListViewItem*> items;
			for (ListViewItem* item = rootItem()->firstChild(); item != nullptr; item = item->nextOpenItem())
			{
				if (isVisibleSelectableRow(item))
					items.push_back(item);
			}
			setSelection(std::move(items));
		}
		else
		{
			// printf("keycode: %d\n", keyCode);
			processed = false;
		}

		if (processed)
		{
			event->preventDefault();
			event->stopPropagation();
		}
	}

	void ListView::onBodyClick(Event* event)
	{
		event->stopPropagation();
		event->preventDefault();
		selectItem(nullptr);
	}

	void ListView::onEmptyAreaClick(Event* event)
	{
		if (event->target() == element->handle)
			onBodyClick(event);
	}

	void ListView::updateScrollbars()
	{
		double scrollLeft = body->element->scrollLeft();
		double scrollTop = body->element->scrollTop();
		double scrollWidth = body->element->scrollWidth();// std::max(body->element->scrollWidth(), header->element->scrollWidth());
		double scrollHeight = body->element->scrollHeight();
		double pageWidth = body->element->clientWidth();
		double pageHeight = body->element->clientHeight();
		scrollHorz->setPosition(scrollLeft / scrollWidth, (scrollLeft + pageWidth) / scrollWidth);
		scrollVert->setPosition(scrollTop / scrollHeight, (scrollTop + pageHeight) / scrollHeight);

		bool horzScrollVisible = (scrollWidth > pageWidth + 1.0);
		scrollHorz->setVisible(horzScrollVisible);

		bool vertScrollVisible = (scrollHeight > pageHeight + 1.0);
		scrollVert->setVisible(vertScrollVisible);

		scrollCorner->setVisible(horzScrollVisible && vertScrollVisible);
	}

	void ListView::onScrollbarScroll()
	{
		double scrollWidth = body->element->scrollWidth();// std::max(body->element->scrollWidth(), header->element->scrollWidth());
		double scrollHeight = body->element->scrollHeight();
		header->element->scrollTo(scrollHorz->getPosition() * scrollWidth, 0.0);
		body->element->scrollTo(scrollHorz->getPosition() * scrollWidth, scrollVert->getPosition() * scrollHeight);
	}

	void ListView::onBodyScroll(Event* event)
	{
		updateScrollbars();
		header->element->scrollTo(body->element->scrollLeft(), 0.0);
		if (scroll)
			scroll();
	}

	void ListView::onItemClick(ListViewItem* item, Event* event)
	{
		// Callbacks may rebuild the list or drop the ListView; pin it and re-check item after each one
		std::shared_ptr<View> pin = weak_from_this().lock();
		size_t detachCountBefore = detachCount;
		auto itemAlive = [&]() { return detachCount == detachCountBefore || containsItem(item); };

		int detail = event->handle["detail"].as<int>();
		event->stopPropagation();

		body->element->focus();
		addClass("focused");

		if (!item->isSelectable())
			return;

		const bool toggle = selectionMode == SelectionMode::extended && (event->getCtrlKey() || event->getMetaKey());
		const bool range = selectionMode == SelectionMode::extended && event->getShiftKey();

		focusItem(item);
		if (range)
			selectRange(anchorItem, item, toggle);
		else if (toggle)
			toggleItem(item);
		else
			selectItem(item);
		if (!itemAlive())
			return;

		// Only a plain click activates the item
		if (toggle || range)
			return;

		if (detail == 1)
		{
			if (clicked)
				clicked(item);
		}
		else if (detail == 2)
		{
			if (doubleClicked)
				doubleClicked(item);

			if (activated && itemAlive())
				activated(item);
		}
	}

	bool ListView::containsItem(const ListViewItem* item) const
	{
		for (const ListViewItem* cur = rootItem()->firstChild(); cur != nullptr; )
		{
			if (cur == item)
				return true;
			if (cur->firstChild())
			{
				cur = cur->firstChild();
				continue;
			}
			while (cur && !cur->nextSibling())
				cur = cur->parent() == rootItem() ? nullptr : cur->parent();
			if (cur)
				cur = cur->nextSibling();
		}
		return false;
	}

	void ListView::onItemContextMenu(ListViewItem* item, Event* event)
	{
		event->stopPropagation();
		event->preventDefault();

		std::shared_ptr<View> pin = weak_from_this().lock();
		size_t detachCountBefore = detachCount;
		body->element->focus();
		addClass("focused");
		if (item->isSelectable())
		{
			focusItem(item);
			if (!item->isSelected()) // keep a multi-selection the item is part of
				selectItem(item);
			if (detachCount != detachCountBefore && !containsItem(item))
				return;
		}

		showContextMenu(item, event->clientX(), event->clientY());
	}

	void ListView::onBodyContextMenu(Event* event)
	{
		event->stopPropagation();
		event->preventDefault();

		std::shared_ptr<View> pin = weak_from_this().lock();
		body->element->focus();
		addClass("focused");
		selectItem(nullptr);

		showContextMenu(nullptr, event->clientX(), event->clientY());
	}

	void ListView::onEmptyAreaContextMenu(Event* event)
	{
		if (event->target() == element->handle)
			onBodyContextMenu(event);
	}

	void ListView::showContextMenu(ListViewItem* item, double clientX, double clientY)
	{
		if (onContextMenu)
		{
			auto menu = std::make_shared<Menu>();
			onContextMenu(item, menu.get());
			if (menu->hasItems())
				menu->showContextMenu(clientX, clientY);
		}
	}

	void ListView::setAlternatingRowColors(bool enable)
	{
		if (enable)
			body->addClass("alternate");
		else
			body->removeClass("alternate");
	}

	void ListView::setItemsSelectable(bool selectable)
	{
		itemsSelectable = selectable;
		if (!itemsSelectable)
		{
			focusItem(nullptr);
			selectItem(nullptr);
		}
	}

	void ListView::scrollToItem(ListViewItem* item, ScrollToHint hint)
	{
		if (item->view)
		{
			double pageHeight = body->element->clientHeight();
			double scrollTop = body->element->scrollTop();
			Rect itemRect = item->view->element->getBoundingClientRect();
			Rect bodyRect = body->element->getBoundingClientRect();
			double offsetTop = itemRect.y - bodyRect.y - body->element->clientTop() + scrollTop;
			double offsetHeight = itemRect.height;
			if (hint == ScrollToHint::ensureVisible)
			{
				if (offsetTop < scrollTop)
					body->element->setScrollTop(offsetTop);
				else if (offsetTop + offsetHeight > scrollTop + pageHeight)
					body->element->setScrollTop(std::max(offsetTop + offsetHeight - pageHeight, 0.0));
			}
			else if (hint == ScrollToHint::positionAtTop)
			{
				body->element->setScrollTop(offsetTop);
			}
			else if (hint == ScrollToHint::positionAtBottom)
			{
				body->element->setScrollTop(std::max(offsetTop + offsetHeight - pageHeight, 0.0));
			}
			else if (hint == ScrollToHint::positionAtCenter)
			{
				body->element->setScrollTop(std::max(offsetTop + (offsetHeight - pageHeight) / 2.0, 0.0));
			}
		}
	}

	ListViewItem* ListView::findItem(const std::string& id, const bool recursive, ListViewItem* item) const
	{
		ListViewItem* child = item != nullptr ? item : rootItem()->firstChild();
		while (child != nullptr)
		{
			if (child->id() == id)
			{
				return child;
			}
			else if (recursive && child->firstChild() != nullptr)
			{
				if (auto foundItem = findItem(id, recursive, child->firstChild()))
					return foundItem;
			}
			child = child->nextSibling();
		}
		return nullptr;
	}

	double ListView::scrollTop() const
	{
		return body->element->scrollTop();
	}

	double ListView::scrollPage() const
	{
		return body->element->clientHeight();
	}

	double ListView::scrollMax() const
	{
		return body->element->scrollHeight();
	}

	void ListView::setScrollTop(double y)
	{
		body->element->setScrollTop(y);
	}

	void ListView::focusItem(ListViewItem* item)
	{
		if (curFocusItem != item)
		{
			if (curFocusItem && curFocusItem->view)
				curFocusItem->view->removeClass("focused");
			curFocusItem = item;
			if (curFocusItem && curFocusItem->view)
				curFocusItem->view->addClass("focused");
			if (curFocusItem)
				scrollToItem(curFocusItem);
		}
	}

	void ListView::selectItem(ListViewItem* item)
	{
		std::vector<ListViewItem*> items;
		if (item)
			items.push_back(item);
		selectItems(std::move(items));
	}

	void ListView::selectItems(std::vector<ListViewItem*> items)
	{
		setSelection(std::move(items));
		anchorItem = curSelectedItems.empty() ? nullptr : curSelectedItems.front();
	}

	void ListView::setSelectionMode(SelectionMode mode)
	{
		selectionMode = mode;
		if (selectionMode == SelectionMode::single && curSelectedItems.size() > 1)
			selectItem(curSelectedItems.front());
	}

	// Keyboard navigation: Shift extends the range from the anchor, Ctrl only moves the focus
	void ListView::navigateToItem(ListViewItem* item, Event* event)
	{
		focusItem(item);
		if (selectionMode == SelectionMode::extended && event->getShiftKey())
			selectRange(anchorItem, item, event->getCtrlKey() || event->getMetaKey());
		else if (selectionMode == SelectionMode::single || (!event->getCtrlKey() && !event->getMetaKey()))
			selectItem(item);
	}

	void ListView::toggleItem(ListViewItem* item)
	{
		std::vector<ListViewItem*> items = curSelectedItems;
		auto it = std::find(items.begin(), items.end(), item);
		if (it != items.end())
			items.erase(it);
		else
			items.push_back(item);
		anchorItem = item;
		setSelection(std::move(items));
	}

	void ListView::selectRange(ListViewItem* from, ListViewItem* to, bool addToSelection)
	{
		// No anchor, or one hidden in a closed folder after selecting from code: the range starts here
		if (!from || !from->view)
		{
			from = to;
			anchorItem = to;
		}

		// Rows run from first to last in list order, whichever way the range was made
		ListViewItem* first = from;
		ListViewItem* last = to;
		ListViewItem* cur = from;
		while (cur && cur != to)
			cur = cur->nextOpenItem();
		if (!cur)
		{
			cur = to;
			while (cur && cur != from)
				cur = cur->nextOpenItem();
			first = to;
			last = cur ? from : to; // not connected: just the clicked row
		}

		std::vector<ListViewItem*> items;
		if (addToSelection)
			items = curSelectedItems;
		for (cur = first; cur != nullptr; cur = cur->nextOpenItem())
		{
			if (isVisibleSelectableRow(cur))
				items.push_back(cur);
			if (cur == last)
				break;
		}
		setSelection(std::move(items));
	}

	// All selection changes end here; selectionChanged fires once, and only if the set of selected items changed
	void ListView::setSelection(std::vector<ListViewItem*> items)
	{
		for (ListViewItem* item : curSelectedItems)
			item->selectedFlag = false;

		std::vector<ListViewItem*> newSelection;
		if (itemsSelectable)
		{
			for (ListViewItem* item : items)
			{
				if (item && item->isSelectable() && !item->selectedFlag)
				{
					item->selectedFlag = true;
					newSelection.push_back(item);
					if (selectionMode == SelectionMode::single)
						break;
				}
			}
		}

		bool changed = newSelection.size() != curSelectedItems.size();
		for (ListViewItem* item : curSelectedItems)
		{
			if (!item->selectedFlag)
			{
				changed = true;
				if (item->view)
					item->view->removeClass("selected");
			}
		}
		for (ListViewItem* item : newSelection)
		{
			if (item->view)
				item->view->addClass("selected");
		}
		curSelectedItems = std::move(newSelection);

		if (changed && selectionChanged)
			selectionChanged();
	}

	// For items leaving the list: drops item's children at any depth (and item itself if includeItem) from the selection
	void ListView::deselectChildren(ListViewItem* item, bool includeItem)
	{
		auto isItemOrChild = [item, includeItem](const ListViewItem* cur)
		{
			for (const ListViewItem* p = includeItem ? cur : cur->parent(); p != nullptr; p = p->parent())
			{
				if (p == item)
					return true;
			}
			return false;
		};

		if (anchorItem && isItemOrChild(anchorItem))
			anchorItem = nullptr;

		std::vector<ListViewItem*> items;
		for (ListViewItem* cur : curSelectedItems)
		{
			if (!isItemOrChild(cur))
				items.push_back(cur);
		}
		if (items.size() != curSelectedItems.size())
			setSelection(std::move(items));
	}

	bool ListView::isVisibleSelectableRow(const ListViewItem* item) const
	{
		return item->isSelectable() && item->view && item->view->getVisible();
	}

	void ListView::clearList()
	{
		selectItem(nullptr); // one selectionChanged instead of one per removed item
		if (root != nullptr)
			root->removeAllChildren();
	}

	int ListView::addColumn(std::string name, double width, bool expanding)
	{
		header->addColumn(name, width, expanding);
		body->updateColumns(header.get());
		return header->getColumnCount() - 1;
	}

	void ListView::setColumnVisible(size_t index, bool visible)
	{
		header->setColumnVisible(index, visible);
		onColumnsUpdated();
	}

	std::vector<std::string> ListView::columnNames() const
	{
		return header->columnNames();
	}

	std::vector<ListViewItem*> ListView::selectedItems()
	{
		return curSelectedItems;
	}

	ListViewItem* ListView::selectedItem()
	{
		auto items = selectedItems();
		return (items.size() == 1) ? items.front() : nullptr;
	}

	void ListView::openItem(ListViewItem* item)
	{
		if (item != root.get())
		{
			item->openFlag = true;
			for (ListViewItem* cur = item->lastChild(); cur != nullptr; cur = cur->prevSibling())
				onItemAttached(cur);
			if (expanded)
				expanded(item);
		}
	}

	void ListView::closeItem(ListViewItem* item)
	{
		if (item != root.get())
		{
			deselectChildren(item, false); // one selectionChanged instead of one per hidden item
			for (ListViewItem* cur = item->firstChild(); cur != nullptr; cur = cur->nextSibling())
				onItemDetached(cur);
			item->openFlag = false;
			if (collapsed)
				collapsed(item);
		}
	}

	void ListView::onItemAttached(ListViewItem* item)
	{
		if (item != root.get())
		{
			createItemView(item);

			if (item->isOpen())
			{
				for (ListViewItem* cur = item->lastChild(); cur != nullptr; cur = cur->prevSibling())
				{
					onItemAttached(cur);
				}
			}
		}
	}

	void ListView::onItemDetached(ListViewItem* item)
	{
		detachCount++;
		if (item != root.get() && item->view)
		{
			if (item == curFocusItem)
				curFocusItem = nullptr;
			if (item == anchorItem)
				anchorItem = nullptr;
			if (item->selectedFlag)
			{
				std::vector<ListViewItem*> items = curSelectedItems;
				items.erase(std::find(items.begin(), items.end(), item));
				setSelection(std::move(items));
			}

			if (item->isOpen())
			{
				for (ListViewItem* cur = item->firstChild(); cur != nullptr; cur = cur->nextSibling())
				{
					onItemDetached(cur);
				}
			}

			if (item->view)
				item->view->detach();
			item->view = nullptr;
		}
	}

	void ListView::createItemView(ListViewItem* item)
	{
		item->view = std::make_shared<ListViewItemView>(item);
		if (item->selectedFlag)
			item->view->addClass("selected");

		item->view->element->addEventListener("click", std::bind_front(&ListView::onItemClick, this, item));
		item->view->element->addEventListener("contextmenu", std::bind_front(&ListView::onItemContextMenu, this, item));

		ListViewItem* nextItem = item;
		while (nextItem && !nextItem->nextSibling())
			nextItem = nextItem->parent();
		if (nextItem)
			nextItem = nextItem->nextSibling();

		body->addViewBefore(item->view, nextItem && nextItem->view ? nextItem->view : nullptr, header.get());

		for (size_t i = 0, count = header->getColumnCount(); i < count; i++)
		{
			item->updateColumn(i);

			std::shared_ptr<View> columnView = item->view->getColumnView(i);
			if (!columnView)
			{
				columnView = std::make_shared<View>();
				item->view->setColumnView(i, columnView);
			}
		}
	}

	void ListView::onColumnViewChanged(ListViewItemView* itemview, size_t i)
	{
		double splitterSize = (i + 1 < header->getColumnCount()) ? 10 : 0;

		std::shared_ptr<View> columnView = itemview->getColumnView(i);

		if (i == 0)
		{
			ListViewItem* item = itemview->getItem();

			int depth = 0;
			ListViewItem* p = item->parent();
			while (p && p != root.get())
			{
				depth++;
				p = p->parent();
			}

			const bool hasChildren = item->firstChild() != nullptr;
			const double indent = depth * 24.0;
			if (indent > 0)
				columnView->element->setStyle("padding-left", std::to_string(indent) + "px");

			if (std::shared_ptr<View> oldToggle = itemview->getTreeToggle())
			{
				oldToggle->detach();
				itemview->setTreeToggle(nullptr);
			}

			if (hasChildren)
			{
				itemview->element->setStyle("position", "relative");

				auto toggleAction = [item]()
				{
					if (item->isOpen())
						item->close();
					else
						item->open();
				};

				std::shared_ptr<View> toggle;
				if (treeToggleCollapsedIcon.empty() == false || treeToggleExpandedIcon.empty() == false)
				{
					auto image = std::make_shared<ImageBox>();
					image->setSize(16, 16);
					image->setSrc(item->isOpen() ? treeToggleExpandedIcon : treeToggleCollapsedIcon);
					ImageBox* imageRaw = image.get();
					image->clicked = [this, toggleAction, item, imageRaw]()
					{
						imageRaw->setSrc(item->isOpen() ? treeToggleCollapsedIcon : treeToggleExpandedIcon);
						toggleAction();
					};
					toggle = image;
				}
				else
				{
					auto label = std::make_shared<TextLabel>(item->isOpen() ? "▾" : "▸");
					TextLabel* labelRaw = label.get();
					label->element->addEventListener("click", [toggleAction, item, labelRaw](Event* e)
					{
						e->stopPropagation();
						labelRaw->setText(item->isOpen() ? "▸" : "▾");
						toggleAction();
					});
					toggle = label;
				}

				toggle->addClass("listviewtreetoggle");
				toggle->element->setStyle("left", std::to_string(depth * 24.0) + "px");

				itemview->setTreeToggle(toggle);
				if (ViewLayout* rowLayout = itemview->getLayout())
					rowLayout->addAbsoluteView(toggle);
			}
		}
		else
		{
			// columnView->element->setStyle("padding-left", "5px");
		}

		if (splitterSize > 0)
			columnView->element->setStyle("padding-right", std::to_string(splitterSize) + "px");
	}

	bool ListView::setFocus()
	{
		body->element->focus();
		return true;
	}
}
