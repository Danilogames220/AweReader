#ifndef READER_HPP
#define READER_HPP
#include <QtCore>
#include <QtWidgets>
#include <mupdf/fitz.h>

#include <qmenubar.h>
#include <qscrollarea.h>

#include "../global-variables.hpp"
#include "./viewer.hpp"
#include "./pdf-handler.hpp"

// TODO: rethink about how to save the position of the pages
class reader_component : public QWidget {
	Q_OBJECT
	

	// TODO: Update the layout of the reader
	protected:
		void showEvent(QShowEvent * event) override;

	// UI stuff
	public: 
		reader_component(std::string doc_path);
		//~reader_component();
		QVBoxLayout reader_c_layout;

		// top panel
                // first bar
                QMenuBar *reader_file_m_bar;
                //QMenuBar *reader_nav_m_bar;

		QWidget top_panel;
		QVBoxLayout top_layout;
			//QPushButton back_button;
			//QLabel current_path_label;
		
		// where the pages will get displayed in the window
		QWidget pages_container;
                QSplitter pages_split;
		QHBoxLayout pages_layout;
			ImageViewer page_viewer;
			page_data **pages;
		
		// bottom buttons
		QWidget bottom_buttons;
		QHBoxLayout bb_layout;
			QPushButton prev_button;
			QLabel current_page;
			QPushButton next_button;

	// stuff related to processing the file
	private: 
                std::string doc_path;

		pdf_handler handler;

		uint64_t current_page_index;

		bool can_resize;
                

		void set_page(int index);

                void init();
                void init_ui();

	public slots:
		void zoom_page(float zoom_factor);
		
		void add_page_to_reader(page_data * page);
		
		void set_next_page();
		void set_prev_page();
		
		void test_print();
		//void init();
	signals:
		void widgetShow();	
};

#endif // READER_HPP
