// PTZControl
// Copyright (C) 2026 Martin Richter (xMRi-Software) - webmaster@m-ri.de
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
// See the GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see
// <https://www.gnu.org/licenses/>.
// 
// SPDX-License-Identifier: GPL-3.0-or-later

// SettingsDlg.cpp : implementation file
//

#include "pch.h"
#include "FileVersionInfo.h"
#include "PTZControl.h"
#include "SettingsDlg.h"
#include "afxdialogex.h"


// CSettingsDlg dialog

IMPLEMENT_DYNAMIC(CSettingsDlg, CDialogEx)

CSettingsDlg::CSettingsDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SETTINGS, pParent)
	, m_bLogitechCameraControl(FALSE)
	, m_iMotorIntervalTimer(0)
{

}

CSettingsDlg::~CSettingsDlg()
{
}

void CSettingsDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_ED_CAMERA, m_strCameraName);
	DDX_Check(pDX, IDC_CH_LOGITECHCONTROL, m_bLogitechCameraControl);
	DDX_Text(pDX, IDC_ED_MOTORTIME, m_iMotorIntervalTimer);
	DDX_Control(pDX, IDC_ED_MOTORTIME, m_edMotorInterval);
	DDX_Control(pDX, IDC_CH_LOGITECHCONTROL, m_chLogitechControl);
	
	// Tooltips
	DDX_Text(pDX, IDC_ED_TOOLTIP_1_1, m_strTooltip[0][0]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_1_2, m_strTooltip[0][1]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_1_3, m_strTooltip[0][2]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_1_4, m_strTooltip[0][3]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_1_5, m_strTooltip[0][4]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_1_6, m_strTooltip[0][5]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_1_7, m_strTooltip[0][6]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_1_8, m_strTooltip[0][7]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_2_1, m_strTooltip[1][0]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_2_2, m_strTooltip[1][1]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_2_3, m_strTooltip[1][2]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_2_4, m_strTooltip[1][3]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_2_5, m_strTooltip[1][4]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_2_6, m_strTooltip[1][5]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_2_7, m_strTooltip[1][6]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_2_8, m_strTooltip[1][7]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_3_1, m_strTooltip[2][0]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_3_2, m_strTooltip[2][1]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_3_3, m_strTooltip[2][2]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_3_4, m_strTooltip[2][3]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_3_5, m_strTooltip[2][4]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_3_6, m_strTooltip[2][5]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_3_7, m_strTooltip[2][6]);
	DDX_Text(pDX, IDC_ED_TOOLTIP_3_8, m_strTooltip[2][7]);

	if (pDX->m_bSaveAndValidate)
		m_iMotorIntervalTimer = min(max(10,m_iMotorIntervalTimer),1000);
}


BEGIN_MESSAGE_MAP(CSettingsDlg, CDialogEx)
	ON_BN_CLICKED(IDC_CH_LOGITECHCONTROL, &CSettingsDlg::OnChLogitechcontrol)
END_MESSAGE_MAP()


// CSettingsDlg message handlers


void CSettingsDlg::OnChLogitechcontrol()
{
	m_edMotorInterval.EnableWindow(!m_chLogitechControl.GetCheck());
}


BOOL CSettingsDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Set the text to be bold
	LOGFONT logfont;
	GetFont()->GetObject(sizeof(LOGFONT),&logfont);
	logfont.lfWeight = FW_BOLD;
	if (m_fontBold.CreateFontIndirect(&logfont))
	{
		// Set bold font
		static const UINT uiBoldCtrls[] = 
		{
			IDC_ST_TITLE, IDC_ST_VERSION, IDC_ST_COPYRIGHT, 0
		};
		for (int i=0; uiBoldCtrls[i]; ++i)
		{
			CWnd *pWnd = GetDlgItem(uiBoldCtrls[i]);
			if (pWnd)
				pWnd->SetFont(&m_fontBold);
		}
	}

	// Programmversion und Copyright laden und anzeigen
	CFileVersionInfo fvi;
	fvi.GetFileVersionInfo();

	CString strVersion, strMask;
	GetDlgItemText(IDC_ST_VERSION,strMask);
	strVersion.FormatMessage(strMask,fvi.GetFileVersion().GetString());
	SetDlgItemText(IDC_ST_VERSION,strVersion);
	SetDlgItemText(IDC_ST_COPYRIGHT,fvi.GetLegalCopyright());

	OnChLogitechcontrol();

	CenterWindow();
	return TRUE;  				  
}
