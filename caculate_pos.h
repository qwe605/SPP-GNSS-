#pragma once
#include<vector>
#include<string>
#include <string.h>
#include <string>
using namespace std;
class caculate_pos
{
public:
	caculate_pos() {

	}
	//这个表示一个特定卫星的PRN号码
	string PRN;
	int count;
	double deltat;//卫星钟差，平差的时候要用
	//这个表示卫星钟的数据time of clock，改正钟差的
	double toc[3];
	//这个表示导航文件的主体数据，具体参考网上的数据解释就行，需要哪个用哪个
	double satlite_data[6][4];
	//这个表示导航文件中最后一行的两个数，电文发送时刻与拟合区间
	double satlite_data_else[2];

	//TOC时刻
	int toc_y;
	int toc_m;
	int toc_d;
	int toc_h;
	int toc_min;
	double toc_sec;

	//GPS周与GPS周内秒
	long gpsweek;
	double sow;
	void XYZ_to_LLH(double X, double Y, double Z, double& lat, double& lon, double& alt);
	void WGS84_to_ENU(double X, double Y, double Z, double X0, double Y0, double Z0, double& e, double& n, double& u);
	void caculate_sat_pos(FILE* file_o, vector<navi_body> nbody, double apx, double apy, double apz, FILE* f_out);
	caculate_pos ctime2gpst(caculate_pos ca);
	double ctime2gpsSec(int a[6]);

	double x;
	double y;
	double z;
	//卫星高度角和方位角
	double azel[2];

};