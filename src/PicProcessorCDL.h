#ifndef __PICPROCESSORCDL_H__
#define __PICPROCESSORCDL_H__

#include "PicProcessor.h"


class PicProcessorCDL: public PicProcessor
{
	public:
		PicProcessorCDL(wxString name, wxString command, wxTreeCtrl *tree, PicPanel *display);
		void createPanel(wxSimplebook* parent);
		bool processPicture(gImage *processdib);
};

#endif
