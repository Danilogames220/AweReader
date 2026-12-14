#include <QtCore>
#include <QtWidgets>
#include <iostream>
#include <qlayoutitem.h>
#include <qline.h>

#include "./reader.hpp"

void reader_component::init_ui() {
        // these have to be pointers or else the program gets a free(): invalid pointer error
        reader_file_m_bar = new QMenuBar();
        //reader_nav_m_bar = new QMenuBar();
        // load ui
	reader_c_layout.setContentsMargins(0, 0, 0, 0);
	setLayout(&reader_c_layout);

	reader_c_layout.addWidget(&top_panel);
	
        // top panel
	top_panel.show();
        
        // work in progress
        top_layout.addWidget(reader_file_m_bar);
        reader_file_m_bar->addMenu("File");
        reader_file_m_bar->addMenu("View");
        reader_file_m_bar->addMenu("Edit");
        reader_file_m_bar->addMenu("Tools");
        reader_file_m_bar->addMenu("Settings");
        reader_file_m_bar->addMenu("Help");
        
        
        auto nav_widget = new QWidget();
        top_layout.addWidget(nav_widget);
        auto reader_nav_m_bar = new QHBoxLayout(nav_widget);

        // side window for pages
        auto side_bar_button =  new QPushButton(">");
        side_bar_button->setToolTip("Show/Hide Side bar");
        reader_nav_m_bar->addWidget(side_bar_button);

        auto line1 = new QFrame();
        line1->setFrameShape(QFrame::VLine);

        reader_nav_m_bar->addWidget(line1);

        //auto spacer = new Q;

        //top_layout.addWidget(reader_nav_m_bar);
        /*
        top_layout.addWidget(reader_nav_m_bar);
        *
        reader_nav_m_bar->addMenu(
                QIcon::fromTheme(QIcon::ThemeIcon::GoNext), ""
        );
        *
        // side window for pages
        reader_nav_m_bar->addMenu(">");
        reader_nav_m_bar->addSeparator();
        reader_nav_m_bar->addMenu("Pages");
        //QIcon icon = QStyle::SP_ToolBarHorizontalExtensionButton;
        */


	reader_c_layout.addWidget(&pages_container);
	reader_c_layout.addWidget(&bottom_buttons);
	setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);

        
	// pages
	pages_container.setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
	pages_container.show();
	pages_layout.setContentsMargins(0, 0, 0, 0);
	pages_split.setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
	page_viewer.setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
	//pages_layout.setContentsMargins(0, 0, 0, 0);
        
        QWidget * test_widget = new QWidget();
	test_widget->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
        QVBoxLayout *test_layout = new QVBoxLayout(test_widget);
        
        QLabel * test_label1 = new QLabel("Bookmarks");
        QPushButton * test_button1 = new QPushButton("button 1");
        QPushButton * test_button2 = new QPushButton("button 2");
        test_layout->addWidget(test_label1);
        test_layout->addWidget(test_button1);
        test_layout->addWidget(test_button2);
        test_layout->addStretch();


        pages_split.addWidget(test_widget);
        pages_split.addWidget(&page_viewer);

        pages_layout.addWidget(&pages_split);
        /*	
        pages_layout.addWidget(test_button);
        pages_layout.addWidget(&page_viewer);
        */

	// bottom options
	bb_layout.setContentsMargins(0, 0, 0, 0);
	bottom_buttons.show();

	current_page.setAlignment(Qt::AlignCenter);

	bb_layout.addWidget(&prev_button);
	bb_layout.addWidget(&current_page);
	bb_layout.addWidget(&next_button);


}
