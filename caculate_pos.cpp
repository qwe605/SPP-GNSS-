#include "caculate_pos.h"
#include <iostream>
#include <stdio.h>
#include<math.h>
#include<string>
#include "file_read.h"
#define C 299792458.0
#define pi 3.1415926535897932384626433832795028841971693993751058209749445923078164062862089986280348253421170679
#define GM 3.986005 * pow(10, 14)
#define we 7.2921151467E-5
#define AA 6378137
#define ff 1/298.257223563
#define e2 pow(0.0818191908426,2)
#define BB 6356752.31424517
using namespace std;

void caculate_pos::caculate_sat_pos(FILE* file_o, vector<navi_body> nbody, double apx, double apy,double apz, FILE* f_out)
{
		////上述参数中，PRN为待匹配的PRN号，arr为输入的数据矩阵，包括导航文件的一些参数，obs_moment为观测时刻
		//// 观测时间是gps秒
		//for (int m = 0; m < size(caa); m++)
		//{
		//	double obs_moment = obs_moment1[m];
		//	vector<caculate_pos>& ca = caa[m];
		//	vector<double>& p1 = P1[m];
		//	for (int num = 0; num < size(ca); num++)
		//	{
		//		double n, n0;
		//		n0 = (sqrt(GM)) / pow(ca[num].satlite_data[1][3], 3);
		//		n = n0 + ca[num].satlite_data[0][2];
		//		//将toc时间转化为GPS秒(参考时刻时间toc)
		//		caculate_pos cax = ca[num].ctime2gpst(ca[num]);
		//		//伪距传播时间，没改钟差
		//		double ts_int = floor(obs_moment - p1[num] / C)- cax.sow;
		//		double ts_sec = -p1[num]/C;
		//		if (ts_sec < 0 && abs(ts_sec) < 1)
		//		{
		//			ts_sec += 1;
		//		}
		//		double ts= ts_int + ts_sec;
		//		//迭代计算后的伪距传播时间，考虑了钟差影响
		//		double tt = ts;
		//		for (int i = 0; i < 2; i++) {
		//			tt = ts - (ca[num].toc[0] + ca[num].toc[1] * tt + ca[num].toc[2] * tt * tt);
		//		};
		//		//计算观测时刻卫星的平近角点
 	//			double A = ca[num].satlite_data[1][3] * ca[num].satlite_data[1][3];
		//		double deln = ca[num].satlite_data[0][2];
		//		double e = ca[num].satlite_data[1][1];
		//		double idot = ca[num].satlite_data[4][0];
		//		double i_0 = ca[num].satlite_data[3][0];
		//		double CUC = ca[num].satlite_data[1][0];
		//		double CUS = ca[num].satlite_data[1][2];
		//		double CRS = ca[num].satlite_data[0][1];
		//		double CRC = ca[num].satlite_data[3][1];
		//		double CIS = ca[num].satlite_data[2][3];
		//		double CIC = ca[num].satlite_data[2][1];
		//		double omg_0 = ca[num].satlite_data[2][2];
		//		double omg_d = ca[num].satlite_data[3][3];
		//		double toes = ca[num].satlite_data[2][0];
		//		//卫星钟差修正值
		//		double deltat = ca[num].toc[0] + ca[num].toc[1] * tt + ca[num].toc[2] * pow(tt, 2);
		//			//卫星信号传播修正后的观测时刻
		//		double t_int = floor(obs_moment - p1[num] / C);
		//		double t_sec = obs_moment - t_int - p1[num] / C - deltat;

		//			//计算卫星轨道参数时的归化时间 
		//			double t11 = t_int - ca[num].satlite_data[2][0];
		//			long double tk = t11 + t_sec;
		//			//Mk为观测卫星瞬间的平近点角，sqrt(GM / (A * A * A))为参考时刻的平均角速度
		//			double Mk = ca[num].satlite_data[0][3] + (sqrt(GM / (A * A * A)) + deln) * tk;

		//			//计算偏近点角E
		//			double E, Ek;
		//			for (n = 0, E = Mk, Ek = 0.0; fabs(E - Ek) > 1E-13 && n < 300; n++) {
		//				Ek = E; E -= (E - e * sin(E) - Mk) / (1.0 - e * cos(E));
		//			}
		//			//计算真近点角f
		//			double f = atan2(sqrt(1 - e * e) * sin(E), cos(E) - e);
		//			double e1 = 1 - pow(ca[num].satlite_data[1][1], 2);

		//			//计算升交点角距u0，卫星矢径r0，轨道倾角i0
		//			double u0 = ca[num].satlite_data[3][2] + f;
		//			double r0 = A * (1 - e * cos(E));
		//			double i0 = i_0 + idot * tk;
		//			double sin_2u = sin(2 * u0), cos_2u = cos(2 * u0);
		//			//对升交角距，卫星矢径，卫星轨道倾角进行摄动改正
		//			//以下是摄动改正计算方法
		//			double uk = u0 + CUS * sin_2u + CUC * cos_2u;
		//			double rk = r0 + CRS * sin_2u + CRC * cos_2u;
		//			double ik = i0 + CIS * sin_2u + CIC * cos_2u;

		//			//计算观测时刻的升交点经度L
		//			double Omegak;
		//			Omegak = omg_0 + (omg_d - we) * tk - we * toes;

		//			//卫星在轨道平面的坐标系中的位置
		//			double xk, yk;
		//			xk = rk * cos(uk);
		//			yk = rk * sin(uk);

		//			//计算卫星在WGS-84坐标系中的位置
		//			double X, Y, Z;
		//			X = xk * cos(Omegak) - yk * cos(ik) * sin(Omegak);
		//			Y = xk * sin(Omegak) + yk * cos(ik) * cos(Omegak);
		//			Z = yk * sin(ik);

		//			if (isnan(X) == true)
		//			{
		//				ca[num].count = -1;
		//			}
		//			else
		//			{
		//				ca[num].count = num;
		//			}
		//			tk = t_sec + t_int - cax.sow;
		//			//计算卫星方位角和高度角
		//			double dis = sqrt((X - apx) * (X - apx) + (Y - apy) * (Y - apy) + (Z - apz) * (Z - apz));
		//			double tau = dis / C;
		//			double ang = we * tau;
		//			double ang_deg = ang * 180 / pi;
		//			//地球自转改正
		//			double XX = X + we * ang * Y;
		//			double YY = Y - we * ang * X;
		//			double ee, nn, uu;
		//			WGS84_to_ENU(XX, YY, Z, apx, apy, apz, ee, nn, uu);
		//			double ELE = acos(sqrt((nn * nn + ee * ee) / (nn * nn + ee * ee + uu * uu)));
		//			double AZI = atan(ee / nn);
		//			//卫星钟差修正值
		//			double dt = ca[num].toc[0] + ca[num].toc[1] * tk + ca[num].toc[2] * pow(tk, 2) - 2 * sqrt(GM * A) * e * sin(E) / pow(C, 2);
		//			ca[num].deltat = dt;
		//			ca[num].x = X;
		//			ca[num].y = Y;
		//			ca[num].z = Z;
		//			ca[num].azel[0] = AZI;
		//			ca[num].azel[1] = ELE;
		//			string s = ca[num].PRN;
		//			if (ca[num].x > 0)
		//			{
		//				fprintf(f_out,"卫星号:");
		//				fprintf(f_out, s.c_str());
		//				fprintf(f_out, ",");
		//				fprintf(f_out, "GPS周内秒:%f,卫星X:%f,卫星Y:%f,卫星Z:%f,卫星钟差:%f,方位角:%f,高度角:%f\n", obs_moment,ca[num].x, ca[num].y, ca[num].z, ca[num].deltat, ca[num].azel[0], ca[num].azel[1]);
		//			}
		//	}

		//}
}

//计算GPS秒
caculate_pos caculate_pos::ctime2gpst(caculate_pos ca)
{
	int year = ca.toc_y;
	int month = ca.toc_m;
	int day = ca.toc_d;
	int hour = ca.toc_h;
	int minute = ca.toc_min;
	double second = ca.toc_sec;
	int DayofMonth = 0;
	int DayofYear = 0;
	int weekno = 0;
	int dayofweek;
	int m;

	//计算从1980年到当前的前一年的天数,DOY,day of year
	for (m = 1980; m < year; m++)
	{
		if ((m % 4 == 0 && m % 100 != 0) || (m % 400 == 0))
		{
			DayofYear += 366;
		}
		else
			DayofYear += 365;
	}
	//计算当前一年内从元月到当前前一月的天数,DIY,day in year
	for (m = 1; m < month; m++)
	{
		if (m == 1 || m == 3 || m == 5 || m == 7 || m == 8 || m == 10 || m == 12)
			DayofMonth += 31;
		else if (m == 4 || m == 6 || m == 9 || m == 11)
			DayofMonth += 30;
		else if (m == 2)
		{
			if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
				DayofMonth += 29;
			else
				DayofMonth += 28;

		}
	}
	DayofMonth = DayofMonth + day - 6;//加上当月天数/减去1980年元月的6日

	ca.gpsweek = (DayofYear + DayofMonth) / 7;//计算GPS周,取整
	dayofweek = (DayofYear + DayofMonth) % 7;//取余,周内天
	//计算GPS时间
	ca.sow = dayofweek * 86400 + hour * 3600 + minute * 60 + second;
	return ca;
}

double caculate_pos::ctime2gpsSec(int a[6])
{
	int year = a[0];
	int month = a[1];
	int day = a[2];
	int hour = a[3];
	int minute = a[4];
	double second = a[5];
	int DayofMonth = 0;
	int DayofYear = 0;
	int weekno = 0;
	int dayofweek;
	int m;

	//计算从1980年到当前的前一年的天数,DOY,day of year
	for (m = 1980; m < year; m++)
	{
		if ((m % 4 == 0 && m % 100 != 0) || (m % 400 == 0))
		{
			DayofYear += 366;
		}
		else
			DayofYear += 365;
	}
	//计算当前一年内从元月到当前前一月的天数,DIY,day in year
	for (m = 1; m < month; m++)
	{
		if (m == 1 || m == 3 || m == 5 || m == 7 || m == 8 || m == 10 || m == 12)
			DayofMonth += 31;
		else if (m == 4 || m == 6 || m == 9 || m == 11)
			DayofMonth += 30;
		else if (m == 2)
		{
			if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
				DayofMonth += 29;
			else
				DayofMonth += 28;

		}
	}
	DayofMonth = DayofMonth + day - 6;//加上当月天数/减去1980年元月的6日

	double gpsweek = (DayofYear + DayofMonth) / 7;//计算GPS周,取整
	dayofweek = (DayofYear + DayofMonth) % 7;//取余,周内天
	//计算GPS时间
	double sow = dayofweek * 86400 + hour * 3600 + minute * 60 + second;

	return sow;
}

// 将 WGS84 坐标系转换为经纬度（纬度lat、经度lon）
void caculate_pos::XYZ_to_LLH(double X, double Y, double Z, double& lat, double& lon, double& alt) {
	double p = sqrt(pow(X,2)  + pow(Y,2));
	// 计算初始的纬度和经度
	alt = sqrt(pow(X,2)  + pow(Y,2) + pow(Z,2)) - sqrt(AA * BB);
	double N = AA;
	lat = atan2(Z * (N + alt),p*(N*(1-e2)+alt));
	lon = atan2(Y, X);
	

	// 牛顿迭代法修正经纬度（使用更高精度的迭代）
	for (int i = 0; i < 1000; i++) {
		double sin_lat = sin(lat);
		double cos_lat = cos(lat);
		N = AA /sqrt(1 - e2 * pow(sin_lat,2));  // 计算修正后的N
		alt = Z / sin_lat - N*(1-e2);  // 计算修正后的高度
		// 使用牛顿迭代法更新纬度
		double lat_new = atan2(Z + N * e2 * sin_lat , p);
		if (abs(lat_new - lat) < 1e-12) {
			break;  // 当纬度更新不再变化时跳出迭代
		}
		lat = lat_new;  // 更新纬度
	}
}


// 从站心坐标系的 WGS84 坐标转换到 ENU 坐标系
void caculate_pos::WGS84_to_ENU(double X, double Y, double Z, double X0, double Y0, double Z0,double& e, double& n, double& u) {
	// 1. 将站点坐标（X0, Y0, Z0）转换为经纬度
	double lat0, lon0, alt0;
	XYZ_to_LLH(X0, Y0, Z0, lat0, lon0, alt0);
	// 2. 计算站点的转换矩阵
	double sin_lat0 = sin(lat0);
	double cos_lat0 = cos(lat0);
	double sin_lon0 = sin(lon0);
	double cos_lon0 = cos(lon0);

	// 3. 计算站点与目标点的差值（delta_X, delta_Y, delta_Z）
	double delta_X = X - X0;
	double delta_Y = Y - Y0;
	double delta_Z = Z - Z0;

	// 4. 计算 ENU 坐标
	e = -sin_lon0 * delta_X + cos_lon0 * delta_Y;
	n = -sin_lat0 * cos_lon0 * delta_X - sin_lat0 * sin_lon0 * delta_Y + cos_lat0 * delta_Z;
	u = cos_lat0 * cos_lon0 * delta_X + cos_lat0 * sin_lon0 * delta_Y + sin_lat0 * delta_Z;
}
