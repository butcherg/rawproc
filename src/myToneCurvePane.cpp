
#include "myToneCurvePane.h"
#include <math.h>
#include <algorithm>
#include <wx/clipbrd.h>
#include "myConfig.h"
#include "util.h"


myToneCurvePane::myToneCurvePane(wxWindow* parent, const wxPoint &pos, const wxSize &size) :
 wxWindow(parent, wxID_ANY, pos, size, wxBORDER_NONE)
{
	scale = 1.0;
	Bind(wxEVT_PAINT, &myToneCurvePane::paintEvent, this);
	Bind(wxEVT_MOUSEWHEEL, &myToneCurvePane::mouseWheelMoved, this);
	Bind(wxEVT_LEFT_DCLICK, &myToneCurvePane::mouseDoubleClicked, this);

}

myToneCurvePane::~myToneCurvePane()
{

}

void myToneCurvePane::OnSize(wxSizeEvent& event) 
{
	event.Skip();
	Refresh();
}

 
void myToneCurvePane::paintEvent(wxPaintEvent & evt)
{
	wxPaintDC dc(this);
	render(dc);
}
 
void myToneCurvePane::paintNow()
{
	wxClientDC dc(this);
	render(dc);
}

void myToneCurvePane::SetCurve(std::vector<float> curve, bool rescale)
{	
	int w,h;
	GetSize(&w,&h);
	if (rescale) {
		scale = (float) w / (float) curve.size();
		resetscale = scale;
		scaleincrement = scale / (float) w;
	}
	
	c = curve;
	//paintNow();
	Refresh();
}

void myToneCurvePane::render(wxDC&  dc)
{
	int range = c.size();
	int linewidth = int(std::max(1.0, 1.0/scale));
	int w, h;
	GetSize(&w, &h);
	dc.Clear();
	unsigned gridcolor = 198;
	dc.SetPen(wxPen(wxColour(gridcolor,gridcolor,gridcolor),1));
	
	dc.DrawLine(w*0.25,0,w*0.25,h);
	dc.DrawLine(w*0.5,0,w*0.5,h);
	dc.DrawLine(w*0.75,0,w*0.75,h);
	
	wxPointList cp;
	for (unsigned i=0; i<range; i++) cp.Append(new wxPoint(w*((float)i/(float)range), h-(h*c[i])));
	
	dc.SetPen(wxPen(wxColour(0,0,0),1));
	dc.DrawLines(&cp);
}


void myToneCurvePane::mouseWheelMoved(wxMouseEvent& event) 
{	
	double increment = scaleincrement;
	if (event.ShiftDown()) increment *= 10.0;
	if (event.ControlDown()) increment *= 100.0;
	if (event.GetWheelRotation() > 0)
		scale += increment;
	else
		scale -= increment;
	if (scale < resetscale) scale = resetscale;
	Refresh();
	
}


void myToneCurvePane::mouseDoubleClicked(wxMouseEvent& event)
{
	scale = resetscale;
	Refresh();
}

 
 

