#include <QtCore>
#include <QtWidgets>

#include <iostream>
#include <string>

#include "./reader.hpp"
#include "./pdf-handler.hpp"

#include "../global-variables.hpp"

page_data::page_data() 
{
	zoom_factor = 1;
	position = QPointF(0,0);
	index = -1;

	pixmap_thread = nullptr;
}

void reader_component::init() {
	// start variables before loading the file 
	current_page_index = 0;
	can_resize = 0;
        
	// start pages with empty pointers
	pages = (page_data**)malloc((handler.page_count)*sizeof(page_data*));
	for (int i = 0; i < handler.page_count; i++)
		pages[i] = nullptr;

	// load pages
	// TODO get this like it was before
	QObject::connect(&handler, &pdf_handler::page_rendered, this, &reader_component::add_page_to_reader);
	QThread * t = QThread::create( [this](void) -> void{
		handler.get_all_pixmap(pages_container.size());
	});

	QObject::connect(t, &QThread::finished, this, [this]{
		// NOTE: pages.size() is from the vector
		current_page.setText(QString::fromStdString(std::format("{} / {}", current_page_index + 1, handler.page_count)));
		
		QObject::connect(&prev_button, &QPushButton::clicked,
			this, &reader_component::set_prev_page);

		QObject::connect(&next_button, &QPushButton::clicked,
			this, &reader_component::set_next_page);

		QObject::connect(&page_viewer, &ImageViewer::zoom_factor,
			this, &reader_component::zoom_page);

	});
	t->start();
}


reader_component::reader_component(std::string doc_path) :
	QWidget(),
	handler(doc_path.c_str()),
	reader_c_layout(this),
	
        // top panel
        top_panel(),
	top_layout(&top_panel),
	
        // pages
	pages_container(),
        pages_split(),
	pages_layout(&pages_container),
	page_viewer(),

	// options
	bottom_buttons(),
	bb_layout(&bottom_buttons),

	prev_button("<-"),
	next_button("->"),
	current_page("Loading...")
{
        init();
        init_ui();
	
};
// useful when testing signals
void reader_component::test_print() {
	puts("test print from reader_component");
}

void reader_component::set_page(int index) {
	if (index < 0 || index >= handler.page_count)
		return;

	// update current page
	if (pages[current_page_index] != nullptr && 
	    pages[index] != nullptr) {
		current_page_index = index;
		page_viewer.setPage(pages[index]);
	}

	// update page index text 
	current_page.setText(QString::fromStdString(
		std::format("{} / {}", current_page_index + 1, handler.page_count)
	));
		
};
void reader_component::set_next_page() {
	set_page(current_page_index + 1);
};
void reader_component::set_prev_page() {
	set_page(current_page_index - 1);
};


void reader_component::showEvent(QShowEvent * event) {
	QWidget::showEvent(event);
	emit widgetShow();
}

void reader_component::zoom_page(float zoom_factor) {
	pages[current_page_index]->pixmap_thread = QThread::create([this, zoom_factor]() {
		handler.get_pixmap(
			current_page_index, 
			pages_container.size()*zoom_factor
		);
	});
	pages[current_page_index]->pixmap_thread->start();
}

void reader_component::add_page_to_reader(page_data * page) {
	int p_index = page->index;
	
	if (pages[p_index] == nullptr) {
		pages[p_index] = page;
		
		// set this to be the current page for the viewer
		if (p_index == current_page_index)
			page_viewer.setPage(page);
	} else {
		pages[p_index]->pixmap = page->pixmap;
		
		page->pixmap_thread = nullptr;
		// update pixmap if this is the one being shown
		if (p_index == current_page_index)
			page_viewer.setPixmap(*page->pixmap);
	}
	
}
