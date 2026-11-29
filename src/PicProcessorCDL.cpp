#include "PicProcessor.h"
#include "PicProcessorCDL.h"
#include "PicProcPanel.h"
//#include "myFloatCtrl.h"
#include "myRowSizer.h"
#include "myConfig.h"
#include "gimage_parse.h"
#include "gimage_process.h"
#include "util.h"
#include "undo.xpm"

#include <vector>

#define CDLENABLE 9100
#define CDLLOCKSLOPE 9101
#define CDLLOCKOFFSET 9102
#define CDLLOCKPOWER 9103


class myFloatSlider: public wxPanel
{
public:
	myFloatSlider(wxWindow *parent, wxWindowID id, wxString label, float value, unsigned precision, float min, float max,const wxPoint &pos=wxDefaultPosition, const wxSize &size=wxDefaultSize): wxPanel(parent, id, pos, size)
	{
		v=r=value;
		p=precision;
		mn=min;
		mx=max;
		lock=false;
	
		//printf("%0.2f\n", (mx-mn) * pow(10,p)); fflush(stdout);
		//printf("v: %0.2f  p: %df  mn: %0.2f  mx: %0.2f\n", v, p, mn, mx); fflush(stdout);
		
		lbl = new wxStaticText(this, wxID_ANY, label, wxDefaultPosition, wxSize(-1,-1));
		val = new wxStaticText(this, wxID_ANY, wxString::Format("%0.2f",v), wxDefaultPosition, wxDefaultSize);
		//wxStaticText(this, wxID_ANY, " ", wxDefaultPosition, wxSize(100,-1));
		slider = new wxSlider(this, wxID_ANY, v * pow(10,p) , (int) mn * pow(10,p), (int) mx * pow(10,p), wxDefaultPosition, wxSize((int)(mx - mn) * pow(10,p),-1));
		
		wxBoxSizer *b = new wxBoxSizer(wxHORIZONTAL);
		//wxSizerFlags flags = wxSizerFlags().Center().Border(wxLEFT|wxRIGHT|wxTOP|wxBOTTOM);
		wxSizerFlags flags = wxSizerFlags();
		b->Add(lbl, flags);
		b->Add(slider, flags);
		b->Add(val, flags);
		SetSizerAndFit(b);
		
		Bind(wxEVT_SLIDER, &myFloatSlider::OnSlider, this);
		
	}
	
	void Reset()
	{
		v=r;
		SetValue(v);
	}
	
	void OnSlider(wxCommandEvent &event)
	{
		v = slider->GetValue() / pow(10,p);
		val->SetLabelText(wxString::Format("%0.2f", v));
		if (lock)
			for (auto p: lp) 
				p->SetValue(v);
		event.Skip();
	}
	
	void SetValue(float value)
	{
		v = value;
		//val->SetLabelText(wxString::Format("%0.2f", v / pow(10,p)));
		val->SetLabelText(wxString::Format("%0.2f", v ));
		slider->SetValue(v * pow(10,p));
		Refresh();
	}
	
	float GetValue()
	{
		return slider->GetValue() / pow(10,p);
	}
	
	void AddPartner(myFloatSlider *p)
	{
		lp.push_back(p);
	}
	
	void SetLock(bool l)
	{
		lock = l;
	}

private:	
	wxStaticText *lbl, *val;
	wxSlider *slider;
	float v, r, mn, mx;
	unsigned p;
	
	bool lock;
	std::vector<myFloatSlider*> lp;
	
};

class CDLPanel: public PicProcPanel
{
	public:
		CDLPanel(wxWindow *parent, PicProcessor *proc, wxString params): PicProcPanel(parent, proc, params)
		{
			Freeze();
			SetSize(parent->GetSize());
			
			std::map<std::string,std::string> parm = parse_cdl(params.ToStdString());
			
			

			enablebox = new wxCheckBox(this, CDLENABLE, _("cdl:"));
			enablebox->SetValue(true);

			sL = new wxCheckBox(this, CDLLOCKSLOPE, "Lock");
			sR = new myFloatSlider(this, wxID_ANY, "slopeR", 1.0, 2, 0.0, 2.0);
			sG = new myFloatSlider(this, wxID_ANY, "slopeG", 1.0, 2, 0.0, 2.0);
			sB = new myFloatSlider(this, wxID_ANY, "slopeB", 1.0, 2, 0.0, 2.0);
			sR->AddPartner(sG);
			sR->AddPartner(sB);
			sG->AddPartner(sR);
			sG->AddPartner(sB);
			sB->AddPartner(sR);
			sB->AddPartner(sG);
			
			oL = new wxCheckBox(this, CDLLOCKOFFSET, "Lock", wxDefaultPosition, wxDefaultSize);
			oR = new myFloatSlider(this, wxID_ANY, "offsetR", 0.0, 2, 0.0, 2.0);
			oG = new myFloatSlider(this, wxID_ANY, "offsetG", 0.0, 2, 0.0, 2.0);
			oB = new myFloatSlider(this, wxID_ANY, "offsetB", 0.0, 2, 0.0, 2.0);
			oR->AddPartner(oG);
			oR->AddPartner(oB);
			oG->AddPartner(oR);
			oG->AddPartner(oB);
			oB->AddPartner(oR);
			oB->AddPartner(oG);
			
			pL = new wxCheckBox(this, CDLLOCKPOWER, "Lock", wxDefaultPosition, wxDefaultSize);
			pR = new myFloatSlider(this, wxID_ANY, "powerR", 1.0, 2, 0.0, 2.0);
			pG = new myFloatSlider(this, wxID_ANY, "powerG", 1.0, 2, 0.0, 2.0);
			pB = new myFloatSlider(this, wxID_ANY, "powerB", 1.0, 2, 0.0, 2.0);
			pR->AddPartner(pG);
			pR->AddPartner(pB);
			pG->AddPartner(pR);
			pG->AddPartner(pB);
			pB->AddPartner(pR);
			pB->AddPartner(pG);
			
			sat = new myFloatSlider(this, wxID_ANY, "saturation", 1.0, 2, 0.0, 2.0);
			
			wxSizerFlags flags = wxSizerFlags().Border(wxLEFT | wxTOP | wxBOTTOM);
			wxSizerFlags patchflags = wxSizerFlags().Center().Border(wxLEFT|wxRIGHT);
			
			myRowSizer *m = new myRowSizer(wxSizerFlags().Expand());
			m->AddRowItem(enablebox, wxSizerFlags(1).Left().Border(wxLEFT|wxTOP));
			m->NextRow(wxSizerFlags().Expand());
			m->AddRowItem(new wxStaticLine(this, wxID_ANY), wxSizerFlags(1).Left().Border(wxLEFT|wxRIGHT|wxTOP|wxBOTTOM));

			m->NextRow(); m->AddRowItem(sL, flags);
			m->NextRow(); m->AddRowItem(sR, flags);
			m->NextRow(); m->AddRowItem(sG, flags);
			m->NextRow(); m->AddRowItem(sB, flags);
			m->NextRow(wxSizerFlags().Expand());m->AddRowItem(new wxStaticLine(this, wxID_ANY), wxSizerFlags(1).Left().Border(wxLEFT|wxRIGHT|wxTOP|wxBOTTOM));
			m->NextRow(); m->AddRowItem(oL, flags);
			m->NextRow(); m->AddRowItem(oR, flags);
			m->NextRow(); m->AddRowItem(oG, flags);
			m->NextRow(); m->AddRowItem(oB, flags);
			m->NextRow(wxSizerFlags().Expand());m->AddRowItem(new wxStaticLine(this, wxID_ANY), wxSizerFlags(1).Left().Border(wxLEFT|wxRIGHT|wxTOP|wxBOTTOM));
			m->NextRow(); m->AddRowItem(pL, flags);
			m->NextRow(); m->AddRowItem(pR, flags);
			m->NextRow(); m->AddRowItem(pG, flags);
			m->NextRow(); m->AddRowItem(pB, flags);
			m->NextRow(wxSizerFlags().Expand());m->AddRowItem(new wxStaticLine(this, wxID_ANY), wxSizerFlags(1).Left().Border(wxLEFT|wxRIGHT|wxTOP|wxBOTTOM));
			m->NextRow(); m->AddRowItem(sat, flags);
			m->End();

			SetSizerAndFit(m);
			SetFocus();
			t.SetOwner(this);
			
			Bind(wxEVT_CHECKBOX, &CDLPanel::onEnable, this, CDLENABLE);
			Bind(wxEVT_CHECKBOX, &CDLPanel::onSlopeLock, this, CDLLOCKSLOPE);
			Bind(wxEVT_CHECKBOX, &CDLPanel::onSlopeOffset, this, CDLLOCKOFFSET);
			Bind(wxEVT_CHECKBOX, &CDLPanel::onSlopePower, this, CDLLOCKPOWER);
			Bind(wxEVT_SLIDER, &CDLPanel::onSlider, this);
			//Bind(wxEVT_BUTTON, &CDLPanel::OnButton, this);
			Bind(wxEVT_TIMER, &CDLPanel::OnTimer,  this);
			//Bind(wxEVT_CHAR_HOOK, &CDLPanel::OnKey,  this);
			Thaw();
		}

		void onEnable(wxCommandEvent& event)
		{
			if (enablebox->GetValue()) {
				q->enableProcessing(true);
				q->processPic();
			}
			else {
				q->enableProcessing(false);
				q->processPic();
			}
		}
		
		void onSlopeLock(wxCommandEvent& event)
		{
			if (sL->GetValue()) {
				sR->SetLock(true);
				sG->SetLock(true);
				sB->SetLock(true);
			}
			else {
				sR->SetLock(false);
				sG->SetLock(false);
				sB->SetLock(false);
			}
		}
		
		void onSlopeOffset(wxCommandEvent& event)
		{
			if (oL->GetValue()) {
				oR->SetLock(true);
				oG->SetLock(true);
				oB->SetLock(true);
			}
			else {
				oR->SetLock(false);
				oG->SetLock(false);
				oB->SetLock(false);
			}
		}
		
		void onSlopePower(wxCommandEvent& event)
		{
			if (pL->GetValue()) {
				pR->SetLock(true);
				pG->SetLock(true);
				pB->SetLock(true);
			}
			else {
				pR->SetLock(false);
				pG->SetLock(false);
				pB->SetLock(false);
			}
		}
		
		void onSlider(wxCommandEvent& event)
		{
			t.Start(500,wxTIMER_ONE_SHOT);
		}
		
		void OnTimer(wxTimerEvent& event)
		{
			q->setParams(wxString::Format("%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f", 
				sR->GetValue(), sG->GetValue(), sB->GetValue(), 
				oR->GetValue(), oG->GetValue(), oB->GetValue(),
				pR->GetValue(), pG->GetValue(), pB->GetValue(),
				sat->GetValue()
				));
			q->processPic();
			Refresh();
			event.Skip();
		}


	private:
		myFloatSlider *sR, *sG, *sB, *oR, *oG, *oB, *pR, *pG, *pB, *sat;
		wxCheckBox *sL, *oL, *pL;
		wxCheckBox *enablebox;
		wxTimer t;

};



PicProcessorCDL::PicProcessorCDL(wxString name, wxString command, wxTreeCtrl *tree, PicPanel *display): PicProcessor(name, command,  tree, display) 
{
	//showParams();
}

void PicProcessorCDL::createPanel(wxSimplebook* parent)
{
	toolpanel = new CDLPanel(parent, this, c);
	parent->ShowNewPage(toolpanel);
	toolpanel->Refresh();
	toolpanel->Update();
}

bool PicProcessorCDL::processPicture(gImage *processdib) 
{
	if (!processingenabled) return true;
	
	((wxFrame*) m_display->GetParent())->SetStatusText(_("cdl..."));
	bool ret = true;
	std::map<std::string,std::string> result;

	std::map<std::string,std::string> params;
	std::string pstr = getParams().ToStdString();

	if (!pstr.empty())
		params = parse_cdl(std::string(pstr));
	
	if (params.find("error") != params.end()) {
		wxMessageBox(params["error"]);
		ret = false; 
	}
	else if (params.find("mode") == params.end()) {  //all variants need a mode, now...
		wxMessageBox("Error - no mode");
		ret = false;
	}
	else { 
		result = process_cdl(*dib, params);
		
		if (result.find("error") != result.end()) {
			wxMessageBox(wxString(result["error"]));
			ret = false;
		}
		else {
			if (paramexists(result,"treelabel")) m_tree->SetItemText(id, wxString(result["treelabel"]));
			m_display->SetModified(true);
			if ((myConfig::getConfig().getValueOrDefault("tool.all.log","0") == "1") || 
				(myConfig::getConfig().getValueOrDefault("tool.cdl.log","0") == "1"))
					log(wxString::Format(_("tool=cdl,%s,imagesize=%dx%d,threads=%s,time=%s"),
						params["mode"].c_str(),
						dib->getWidth(), 
						dib->getHeight(),
						result["threadcount"].c_str(),
						result["duration"].c_str())
					);
		}
	}

	dirty=false;
	((wxFrame*) m_display->GetParent())->SetStatusText("");
	return ret;
}




