#include "PicProcessor.h"
#include "PicProcessorAgX.h"
#include "PicProcPanel.h"
#include "myRowSizer.h"
#include "myConfig.h"
#include "gimage_parse.h"
#include "gimage_process.h"
#include "util.h"
#include "undo.xpm"

#include <vector>

#define AGXENABLE 9100
#define AGXLOCKSLOPE 9101
#define AGXLOCKOFFSET 9102
#define AGXLOCKPOWER 9103
#define AGXLINEAR 9104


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

class AgXPanel: public PicProcPanel
{
	public:
		AgXPanel(wxWindow *parent, PicProcessor *proc, wxString params): PicProcPanel(parent, proc, params)
		{
			Freeze();
			SetSize(parent->GetSize());
			
			std::map<std::string,std::string> parm = parse_agx(params.ToStdString());
			
			enablebox = new wxCheckBox(this, AGXENABLE, _("cdl:"));
			enablebox->SetValue(true);

			//parm tool.agx.slope.min: minimum slider value for sll slope sliders.  Default=0.00
			float slopemin = atof(myConfig::getConfig().getValueOrDefault("tool.agx.slope.min","0.00").c_str());
			//parm tool.agx.slope.max: maximum slider value for all slope sliders.   Default=2.50
			float slopemax = atof(myConfig::getConfig().getValueOrDefault("tool.agx.slope.max","2.50").c_str());
			//parm tool.agx.slope.default: default slider value for all slope sliders.  Default=1.00
			float slopedef = atof(myConfig::getConfig().getValueOrDefault("tool.agx.slope.default","1.00").c_str());
			sL = new wxCheckBox(this, AGXLOCKSLOPE, "Slope Lock");
			sR = new myFloatSlider(this, wxID_ANY, "slopeR", slopedef, 2, slopemin, slopemax);
			sG = new myFloatSlider(this, wxID_ANY, "slopeG", slopedef, 2, slopemin, slopemax);
			sB = new myFloatSlider(this, wxID_ANY, "slopeB", slopedef, 2, slopemin, slopemax);
			sR->AddPartner(sG);
			sR->AddPartner(sB);
			sG->AddPartner(sR);
			sG->AddPartner(sB);
			sB->AddPartner(sR);
			sB->AddPartner(sG);
			
			//parm tool.agx.offset.min: minimum slider value for sll offset sliders.  Default=-1.00
			float offsetmin = atof(myConfig::getConfig().getValueOrDefault("tool.agx.offset.min","-1.00").c_str());
			//parm tool.agx.offset.max: maximum slider value for all offset sliders.   Default=1.00
			float offsetmax = atof(myConfig::getConfig().getValueOrDefault("tool.agx.offset.max","1.00").c_str());
			//parm tool.agx.offset.default: default slider value for all offset sliders.  Default=0.00
			float offsetdef = atof(myConfig::getConfig().getValueOrDefault("tool.agx.offset.default","0.00").c_str());
			oL = new wxCheckBox(this, AGXLOCKOFFSET, "Offset Lock", wxDefaultPosition, wxDefaultSize);
			oR = new myFloatSlider(this, wxID_ANY, "offsetR", offsetdef, 2, offsetmin, offsetmax);
			oG = new myFloatSlider(this, wxID_ANY, "offsetG", offsetdef, 2, offsetmin, offsetmax);
			oB = new myFloatSlider(this, wxID_ANY, "offsetB", offsetdef, 2, offsetmin, offsetmax);
			oR->AddPartner(oG);
			oR->AddPartner(oB);
			oG->AddPartner(oR);
			oG->AddPartner(oB);
			oB->AddPartner(oR);
			oB->AddPartner(oG);
			
			//parm tool.agx.power.min: minimum slider value for sll power sliders.  Default=0.01
			float powertmin = atof(myConfig::getConfig().getValueOrDefault("tool.agx.power.min","0.01").c_str());
			//parm tool.agx.power.max: maximum slider value for all power sliders.   Default=2.00
			float powermax = atof(myConfig::getConfig().getValueOrDefault("tool.agx.power.max","2.00").c_str());
			//parm tool.agx.power.default: default slider value for all power sliders.  Default=1.00
			float powerdef = atof(myConfig::getConfig().getValueOrDefault("tool.agx.power.default","1.00").c_str());
			pL = new wxCheckBox(this, AGXLOCKPOWER, "Power Lock", wxDefaultPosition, wxDefaultSize);
			pR = new myFloatSlider(this, wxID_ANY, "powerR", powerdef, 2, powertmin, powermax);
			pG = new myFloatSlider(this, wxID_ANY, "powerG", powerdef, 2, powertmin, powermax);
			pB = new myFloatSlider(this, wxID_ANY, "powerB", powerdef, 2, powertmin, powermax);
			pR->AddPartner(pG);
			pR->AddPartner(pB);
			pG->AddPartner(pR);
			pG->AddPartner(pB);
			pB->AddPartner(pR);
			pB->AddPartner(pG);
			
			//parm tool.agx.saturation.min: minimum slider value for sll saturation sliders.  Default=0.00
			float sattmin = atof(myConfig::getConfig().getValueOrDefault("tool.agx.saturation.min","0.00").c_str());
			//parm tool.agx.saturation.max: maximum slider value for all saturation sliders.   Default=2.00
			float satmax = atof(myConfig::getConfig().getValueOrDefault("tool.agx.saturation.max","2.00").c_str());
			//parm tool.agx.saturation.default: default slider value for all saturation sliders.  Default=0.00
			float satdef = atof(myConfig::getConfig().getValueOrDefault("tool.agx.saturation.default","1.00").c_str());
			sat = new myFloatSlider(this, wxID_ANY, "saturation", satdef, 2, sattmin, satmax);
			
			lin = new wxCheckBox(this, AGXLINEAR, "Linear Output", wxDefaultPosition, wxDefaultSize);
			
			if (parm.size() > 0) {
				sR->SetValue(atof(parm["slopeR"].c_str()));
				sG->SetValue(atof(parm["slopeG"].c_str()));
				sB->SetValue(atof(parm["slopeB"].c_str()));
				oR->SetValue(atof(parm["offsetR"].c_str()));
				oG->SetValue(atof(parm["offsetG"].c_str()));
				oB->SetValue(atof(parm["offsetB"].c_str()));
				pR->SetValue(atof(parm["powerR"].c_str()));
				pG->SetValue(atof(parm["powerG"].c_str()));
				pB->SetValue(atof(parm["powerB"].c_str()));
				sat->SetValue(atof(parm["saturation"].c_str()));
				if (parm.find("linear") != parm.end()) lin->SetValue(true);
			}
			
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
			m->NextRow(); m->AddRowItem(lin, flags);
			m->End();

			SetSizerAndFit(m);
			SetFocus();
			t.SetOwner(this);
			
			Bind(wxEVT_CHECKBOX, &AgXPanel::onEnable, this, AGXENABLE);
			Bind(wxEVT_CHECKBOX, &AgXPanel::onSlopeLock, this, AGXLOCKSLOPE);
			Bind(wxEVT_CHECKBOX, &AgXPanel::onSlopeOffset, this, AGXLOCKOFFSET);
			Bind(wxEVT_CHECKBOX, &AgXPanel::onSlopePower, this, AGXLOCKPOWER);
			Bind(wxEVT_CHECKBOX, &AgXPanel::onLinear, this, AGXLINEAR);
			Bind(wxEVT_SLIDER, &AgXPanel::onSlider, this);
			//Bind(wxEVT_BUTTON, &AgXPanel::OnButton, this);
			Bind(wxEVT_TIMER, &AgXPanel::OnTimer,  this);
			//Bind(wxEVT_CHAR_HOOK, &AgXPanel::OnKey,  this);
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
		
		void onLinear(wxCommandEvent& event)
		{
			processAX();
			Refresh();
		}
		
		void OnTimer(wxTimerEvent& event)
		{
			processAX();
			Refresh();
			event.Skip();
		}
		
		void processAX()
		{
			wxString linear = "";
			if (lin->GetValue()) linear = ",linear";
			q->setParams(wxString::Format("%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f%s", 
				sR->GetValue(), sG->GetValue(), sB->GetValue(), 
				oR->GetValue(), oG->GetValue(), oB->GetValue(),
				pR->GetValue(), pG->GetValue(), pB->GetValue(),
				sat->GetValue(),
				linear
				));
			q->processPic();
		}


	private:
		myFloatSlider *sR, *sG, *sB, *oR, *oG, *oB, *pR, *pG, *pB, *sat;
		wxCheckBox *sL, *oL, *pL, *lin;
		wxCheckBox *enablebox;
		wxTimer t;

};



PicProcessorAgX::PicProcessorAgX(wxString name, wxString command, wxTreeCtrl *tree, PicPanel *display): PicProcessor(name, command,  tree, display) 
{
	//showParams();
}

void PicProcessorAgX::createPanel(wxSimplebook* parent)
{
	toolpanel = new AgXPanel(parent, this, c);
	parent->ShowNewPage(toolpanel);
	toolpanel->Refresh();
	toolpanel->Update();
}

bool PicProcessorAgX::processPicture(gImage *processdib) 
{
	if (!processingenabled) return true;
	
	((wxFrame*) m_display->GetParent())->SetStatusText(_("agx..."));
	bool ret = true;
	std::map<std::string,std::string> result;

	std::map<std::string,std::string> params;
	std::string pstr = getParams().ToStdString();

	if (!pstr.empty())
		params = parse_agx(std::string(pstr));
	
	if (params.find("error") != params.end()) {
		wxMessageBox(params["error"]);
		ret = false; 
	}
	else if (params.find("mode") == params.end()) {  //all variants need a mode, now...
		wxMessageBox("Error - no mode");
		ret = false;
	}
	else { 
		result = process_agx(*dib, params);
		
		if (result.find("error") != result.end()) {
			wxMessageBox(wxString(result["error"]));
			ret = false;
		}
		else {
			if (paramexists(result,"treelabel")) m_tree->SetItemText(id, wxString(result["treelabel"]));
			m_display->SetModified(true);
			if ((myConfig::getConfig().getValueOrDefault("tool.all.log","0") == "1") || 
				(myConfig::getConfig().getValueOrDefault("tool.agx.log","0") == "1"))
					log(wxString::Format(_("tool=agx,%s,imagesize=%dx%d,threads=%s,time=%s"),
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




