// UrlString.h : include file for standard system include files,

#ifndef __URLSTRING__
#define __URLSTRING__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//SVMassangerDlg.cpp
//0부터
//#define STRING_TRAFFIC_1   "My MYbi"
#define URL_TRAFFIC_1		"http://t-money.co.kr/jsp/newpub/itmoney/charge/chargeSelectMember.jsp" //My MYbi
//#define STRING_TRAFFIC_2   "마이비서비스"
//#define URL_TRAFFIC_2			"http://www.mybi.co.kr/service_info/info_cards.asp" //마이비서비스
//#define STRING_TRAFFIC_3   "고객센터"
//#define URL_TRAFFIC_3		"http://www.mybi.co.kr/customer/cst_center.asp" //고객센터
//#define STRING_TRAFFIC_4   "Shopping"
//#define URL_TRAFFIC_4			"http://www.mybi.co.kr/eshop/cards_shopping.asp" //Shopping
//#define STRING_TRAFFIC_5   "이벤트"
#define URL_TRAFFIC_5		"http://t-money.co.kr/jsp/newpub/corpInfo/shop.jsp"
//#define STRING_TRAFFIC_6   "회사소개"
//#define URL_TRAFFIC_6		"http://www.mybi.co.kr/company_info/mybi_vision.asp" //회사소개
//#define STRING_TRAFFIC_7   "홈페이지"
//#define URL_TRAFFIC_7		"http://www.mybi.co.kr" //홈페이지

//10부터
#define STRING_KICA   "조회"
#define URL_KICA		"http://www.signgate.com" //한국정보인증기관

//30부터
#define STRING_ENTERPRISE_1		"교통센터"
#define URL_ENTERPRISE_1			"http://www.seoulmetro.co.kr/smt/smt_index.jsp?m_def=1&ss_def=0&leftM_def=0&leftS_def=0" 
#define STRING_ENTERPRISE_2		"지하철 이용안내"
#define URL_ENTERPRISE_2			"http://www.seoulmetro.co.kr/info/info_index.jsp?m_def=2&ss_def=0&leftM_def=0&leftS_def=0"
#define STRING_ENTERPRISE_3		 "안전&&환경"
#define URL_ENTERPRISE_3			"http://www.seoulmetro.co.kr/safe/se_index.jsp?m_def=3&ss_def=0&leftM_def=0&leftS_def=0" 
#define STRING_ENTERPRISE_4		"문화마당"
#define URL_ENTERPRISE_4			"http://www.seoulmetro.co.kr/culture/cu_index.jsp?m_def=4&ss_def=0&leftM_def=0&leftS_def=0"
#define STRING_ENTERPRISE_5		 "알림마당"
#define URL_ENTERPRISE_5			"http://www.seoulmetro.co.kr/pr/pr_index.jsp?m_def=5&ss_def=0&leftM_def=0&leftS_def=0"
#define STRING_ENTERPRISE_6		 "고객마당"
#define URL_ENTERPRISE_6			"http://www.seoulmetro.co.kr/cs/cs_index.jsp?m_def=6&ss_def=0&leftM_def=0&leftS_def=0"
#define STRING_ENTERPRISE_7		 "서울메트로"
#define URL_ENTERPRISE_7			"http://www.seoulmetro.co.kr/company/sm_index.jsp?m_def=7&ss_def=0&leftM_def=0&leftS_def=0" 


//40번 애니쿼터스 사이트
#define STRING_ANYQ_SURPORT		"도움말"
#define  URL_SURPORT			"http://www.ianyq.com/new_page.php?code=download_c&l_m=2"  //
#define STRING_ANYQ_NEWGOODS   "신제품정보/구매"
#define  URL_NEWGOODS			"http://ianyq.com/goods_list.php?Index=1"			//
#define STRING_ANYQ_PAQ			"PAQ"
#define  URL_PAQ				"http://ianyq.com/board_list.php?boardIndex=10&l_m=4"		//
#define STRING_ANYQ_ANYQ		"AnyQuitious 홈페이지"
#define  URL_ANYQ				"http://ianyq.com"											//

//애니쿼터스 <CPopupDlg>
#define URL_ANYQ_COMMUNITY "http://ianyq.com/board_list.php?boardIndex=6&l_m=3"

//T-Momey string
#define STRING_TMOMEY_1		"인터넷 충전"
#define STRING_TMOMEY_2		"마이 페이지"
#define STRING_TMOMEY_3		"교통 마일리지"
#define STRING_TMOMEY_4		"카드 등록"
#define STRING_TMOMEY_5		"고객 센터"
#define STRING_TMOMEY_6		"교통카드 구입"
#define STRING_TMOMEY_7		"자동 로그인"


//T-Money pop <CPopPointDlg>
#define  URL_T_MONEY_FIND  "http://t-money.co.kr/jsp/newpub/member/LoginRM.jsp?url=/jsp/newpub/itmoney/mileage/mileageSearchTotal.jsp&lc=sscp.web.newpub.itmoney.mileage.cmd.RetrieveMileageTotalListCmd&lp=/jsp/newpub/itmoney/mileage/mileageSearchTotal.jsp"
#define  URL_T_MONEY_CHANGE "http://t-money.co.kr/jsp/newpub/member/LoginRM.jsp?url=/jsp/newpub/itmoney/mileage/mileageTransMain.jsp&lc=&lp="
#define  URL_T_MONEY_GIVE "http://t-money.co.kr/ITmServlet?tc=sscp.web.newpub.itmoney.mileage.cmd.MileageDonationCmd"

//T-Money <CPopInquiryDlg>
#define  URL_T_MONEY_BASEINFO "http://t-money.co.kr/jsp/newpub/member/MemberInfoMM.jsp"
#define  URL_T_MONEY_CHARGING_LIQUIDATION  "http://t-money.co.kr/jsp/newpub/member/TradeSearchMM.jsp"

//T-Money <CPopCustomDlg>
#define  URL_T_MONEY_FAQ "http://t-money.co.kr/jsp/newpub/faqBoard/FAQBoardMM.jsp"
#define  URL_T_MONEY_CHARGING "http://t-money.co.kr/jsp/newpub/itmoney/charge/recharge/rechargeMain.jsp"

//T-Money <CPopCardDlg>
#define  URL_T_MONEY_MAN_CHARGING "http://t-money.co.kr/jsp/newpub/onlineService/CardRegisterMM.jsp"
#define  URL_T_MONEY_CHILD_CHARGING "http://t-money.co.kr/jsp/newpub/register/YouthCardRegist.jsp"


#endif//__URLSTRING__