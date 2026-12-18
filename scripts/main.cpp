#include <QtWidgets>
#include <iostream>
#include <qnamespace.h>
#include <string>

#include "./reader/reader.hpp"


class main_window : public QWidget {
	//Q_OBJECT
	
	public:
		main_window();
		
		QVBoxLayout main_layout;
		reader_component* rc;

};

main_window::main_window() :
	QWidget(),
	main_layout()
{
	setWindowTitle("PDF Reader");
	
	showMaximized();
	//show();
	setLayout(&main_layout);
	main_layout.setContentsMargins(0, 0, 0, 0);
        
        
        // temporary stuff
	if (QCoreApplication::arguments().size() > 1) {
		printf("Opening \"%s\"\n", QCoreApplication::arguments()[1].toStdString().c_str());
		rc = new reader_component(
                        QCoreApplication::arguments()[1].toStdString()
                );
		main_layout.addWidget(rc);
                
        } else {
                auto file_path_manual = new QLineEdit();
                file_path_manual->setPlaceholderText("document.pdf");
                file_path_manual->setFixedWidth(200);
                file_path_manual->setAlignment(Qt::AlignHCenter);
                auto path_select_button = new QPushButton("Open"); 
                path_select_button->setFixedWidth(200);
                auto path_label = new QLabel("Enter doc path");

                
                //main_layout.addStretch();
                main_layout.setAlignment(Qt::AlignCenter);
		main_layout.addWidget(path_label);
		main_layout.addWidget(file_path_manual);
		main_layout.addWidget(path_select_button);
                //main_layout.addStretch();
                

                QObject::connect(path_select_button, &QPushButton::pressed, 
                        [
                                this,
                                path_label,
                                file_path_manual,
                                path_select_button
                        ]
                {
                        std::string path = file_path_manual->text().toStdString();
                        delete path_label;
                        delete file_path_manual;
                        delete path_select_button;
                        
			rc = new reader_component(
                               path 
                        );
                        //main_layout.insertWidget(main_layout.count()-2, rc);
			main_layout.addWidget(rc);
                });

        }
        
}

int main(int argc, char * argv[]) {
	QApplication app(argc, argv);
	main_window window = main_window();
	
	//main_dir = QDir(QCoreApplication::applicationDirPath());

	return app.exec();
}
