#define _CRT_SECURE_NO_WARNINGS 1
#define n_num 3
#define n_num2 0 //所用频率
#define fre_1 pow(1227.60,2)
#define fre_2 pow(1575.42,2)
#define C 299792458
//35为o文件卫星观测数据,尽量大就行
#define numm 80
#include<iostream>
#include<vector>
#include<fstream>
#include"file_read.h"
#include"caculate_pos.h"
#include"caculate_SPP.h" 
using namespace std;

//GPS周内秒
double ctime2gpsSec(int year,int month,int day,int hour,int minute,double second)
{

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


int main()
{
	//构造读文件的类
	file_read fr;
	//构造头文件的类
	struct obs_head o_head;
	//2025 1.1
	string broadcastFile = "D:\\spp\\SPP2\\file\\urum0320.22o";
	string navigationFile = "D:\\spp\\SPP2\\file\\brdm0320.22p";
	string ionoFile = "D:\\spp\\SPP2\\file\\CGIM3620.24N";
	string output = "D:\\spp\\\\SPP2\\oytput2_1.1.txt";
	string output2 = "D:\\spp\\SPP2\\oytput2_sat.txt";
	file_read fr1(broadcastFile, navigationFile);
	//读o文件
	FILE* f_obs = fopen(broadcastFile.c_str(), "r");
	FILE* f_nav = fopen(navigationFile.c_str(), "r");
	FILE* f_out = fopen(output.c_str(), "w");
	FILE* f_out2 = fopen(output2.c_str(), "w");
	FILE* f_ion = fopen(ionoFile.c_str(), "r");
	//获取o文件历元数
	int head_o_num = 0;
    int o_epoch_num = fr.get_epoch_num(f_obs,&head_o_num);
	obs_epoch* o_epoch = new obs_epoch[o_epoch_num];
	//利用read_ofile将观测数据保存进fr1，头文件数据保存进ohead结构体，观测历元数据保存进oepoch
 	fr.read_ohfile(o_head, o_epoch, broadcastFile,fr1);
	//测站粗略坐标
	double apX = o_head.approx_x,apY=o_head.approx_y,apZ=o_head.approx_z;

	//卫星类型和数目
	int sat_num = o_epoch->sat_num;
	string sat_prn = o_epoch->sat_prn;

	//观测历元此时存储在o_epoch对象中
    //观测的伪距，载波相位观测值在fr1.observation中

	////接下来将所有卫星的prn号按顺序存到容器中
	//vector<string> vec_num;
	//vector<vector <string>> vvec_num;
	//for (int i = 0; i <o_epoch_num; i++)
	//{
	//	for (int j = 0; j < 240; j++)
	//	{
	//		if (o_epoch[i].sat_prn[j] == 'G')
	//		{
	//			string s1;
	//			string s2;
	//			s1.push_back(o_epoch[i].sat_prn[j + 1]);
	//			s2.push_back(o_epoch[i].sat_prn[j + 2]);
	//			vec_num.push_back("G"+s1 + s2);
	//		}
	//	}
	//	vvec_num.push_back(vec_num);
	//	vec_num.clear();
	//}

	vector<char> vec_char;
	//读取前N个卫星数据
	int N=0;
	int m=0;
	//获取n文件头文件行数为m，所含历元数N
	fr.get_head_nav_date(f_nav, &m, &N);
	//nbody存N文件数据，nbody2为匹配后的N文件数据
	vector<navi_body> nbody(N);
	vector<navi_body> nbody1(numm);
	vector<vector<navi_body>> nbody2;
	//const int NN = size(vvec_num);
	//bool flag = 0;
	////o文件与n文件历元时间差初始化为1000000
	//double delta = 1000000;
	//double** delta2;
	////二维指针替代二维数组存储o文件与n文件历元时间差
	//delta2 = (double**)malloc(sizeof(double*) * NN);
	//for (int i = 0; i < NN; i++)delta2[i] = (double*)malloc(sizeof(double) * numm);
	////初始化
	//for (int i = 0; i < NN; i++)
	//{
	//	double* a = delta2[i];
	//	for (int j = 0; j < numm; j++)
	//	{
	//		*&delta2[i][j] = 1000000; 
	//	}
	//}
	//读取电离层数据
	double ion[8];
	//fr.read_ion(f_ion, ion);
	//读取N文件数据，重新搞一个ff_nav,之前的f_nav读完了
	FILE* ff_nav = fopen(navigationFile.c_str(), "r");
	fr.read_nfile(nbody, m,ff_nav,ion);
	//找到ON文件历元时间差分最小的时间差
	//for (int i = 0; i < o_epoch_num; i++) {
	//	for (int k = 0; k < vvec_num[i].size(); k++)
	//	{
	//		string substr = (vvec_num[i][k]);
	//		for (int j = 0; j < N; j++) {
	//			if (nbody[j].PRN == substr)
	//			{ 
	//				    //转为周内秒
	//				    double toc_sec = ctime2gpsSec(nbody[j].toc_y, nbody[j].toc_m, nbody[j].toc_d, nbody[j].toc_h, nbody[j].toc_min, nbody[j].toc_sec);
	//					double sec = ctime2gpsSec(o_epoch[i].y, o_epoch[i].m, o_epoch[i].d, o_epoch[i].h, o_epoch[i].min, o_epoch[i].sec);
	//					delta = abs(toc_sec-sec);
	//					//找到时间差分小于两小时的最小的
	//					if (delta < 7201&&(*&delta2[i][k]>delta))
	//					{
	//						*&delta2[i][k] = delta;
	//					}
	//			}
	//		}
	//	}
	//}
	////利用之前找到的ON文件历元差最小的时间进行ON文件的匹配，匹配后符合O文件的存入nbody2
	//for (int i = 0; i < o_epoch_num; i++) {
	//	//初始化nbody1
	//	vector<navi_body> nbody1(numm);
	//	for (int k = 0; k < vvec_num[i].size(); k++)
	//	{
	//		//获取o文件第i历元的第k个卫星号
	//		string substr = (vvec_num[i][k]);
	//		for (int j = 0; j < N; j++) {
	//			//进行卫星号的匹配
	//			if (nbody[j].PRN == substr)
	//			{
	//				double toc_sec = ctime2gpsSec(nbody[j].toc_y, nbody[j].toc_m, nbody[j].toc_d, nbody[j].toc_h, nbody[j].toc_min, nbody[j].toc_sec);
	//				double sec = ctime2gpsSec(o_epoch[i].y, o_epoch[i].m, o_epoch[i].d, o_epoch[i].h, o_epoch[i].min, o_epoch[i].sec);
	//				delta = abs(toc_sec - sec);
	//				//计算ON历元时间差，进行时间匹配
	//				if (delta== *&delta2[i][k])
	//				{
	//					//匹配成功后将N文件数据赋给相应大小的o文件，然后匹配下一颗
	//					fr.n_body2n_body(nbody1[k], nbody[j]);
	//					flag = 1;
	//					break;
	//				}
	//			}
	//		}
	//	}
	//	//完成每个历元的匹配后，若匹配成功，把nbody1赋值给nbody2
	//	if (flag == 1)
	//	{
	//		nbody2.push_back(nbody1);
	//		flag = 0;
	//	}
	//}
	//for (int m = 0; m < size(ca1); m++)
	//{
	//	vector<caculate_pos>& ca_2 = ca1[m];
	//	for (int i = 0; i < size(ca_2); i++) {
	//		double PP_1 = fr1.observation[m][i][n_num];
	//		double PP_2 = fr1.observation[m][i][n_num2];
	//		double LL = fre_1 * PP_1 / (fre_1 - fre_2) - fre_2 * PP_2 / (fre_1 - fre_2);
	//		p1.push_back(LL);
	//	}
	//	P1.push_back(p1);
	//	p1.clear();
	//}
	caculate_pos caDioaYong;
	//计算卫星的位置和高度角
	caDioaYong.caculate_sat_pos(f_obs,nbody,apX,apY,apZ,f_out2);

	//实例化一个单点定位计算对象
	caculate_SPP cap;
	//进行SPP
	//cap.caculate(ca1, fr1,o_epoch,ion,apX, apY, apZ,apX,apY,apZ,f_out, f_out2);

}
