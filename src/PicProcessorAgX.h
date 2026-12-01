#ifndef __PICPROCESSORAGX_H__
#define __PICPROCESSORAGX_H__

#include "PicProcessor.h"


class PicProcessorAgX: public PicProcessor
{
	public:
		PicProcessorAgX(wxString name, wxString command, wxTreeCtrl *tree, PicPanel *display);
		void createPanel(wxSimplebook* parent);
		bool processPicture(gImage *processdib);
};

#endif
