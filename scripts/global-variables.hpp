#ifndef GLOBAL_VARIABLES_HPP
#define GLOBAL_VARIABLES_HPP

#include <QtWidgets>
#include <pthread.h>

#include <string>

// Used in the reader
class page_data {
	public:
		// the number that the page size was multiplied to be the size of the page
		// for now the program dosent need to store the current zoom
		float zoom_factor;
		// page number
		int index;
		QPixmap * pixmap;
		QPointF position;
		
		// thread for rendering a new pixmap for the page
		QThread * pixmap_thread;
		//pthread_t * pixmap_thread;

		page_data();

};

#endif
