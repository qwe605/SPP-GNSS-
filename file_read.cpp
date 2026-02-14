#define _CRT_SECURE_NO_WARNINGS 1
#define numm 35
#include<iostream>
#include<cmath>
#include <iomanip>
#include <string.h>
#include <sstream>
#include <fstream>
#include <string>
#include "file_read.h"
#define MAXRINEX 700
using namespace std;

void file_read::read_ohfile(struct obs_head& o_head,struct obs_epoch* o_epoch, string broadcast_file, file_read& file_read)
{
	//读取数据
	const char* fileName = broadcast_file.c_str();


	//读入文件
	FILE* fp_obs=fopen(fileName,"r");

	int nn = 0;
	int n = 0;//历元数
	int i = 0;//第i颗卫星
	int j = 0;//第i颗卫星的第j行观测值
	int k = 0;//第j行第k个观测值
	char buff[MAXRINEX] = { 0 };
	char flag = { 0 };//判断符号
	char* lable = buff + 60;
	//文件总行数
	int allHangNum = 0;
	//观测值系统数
	int num = 0;
	//while循环主要是头部数据的读取
	while (fgets(buff, MAXRINEX, fp_obs))
	{
		//对于头结构体进行数据提取
		if (strstr(lable, "RINEX VERSION / TYPE"))
		{
			//从字符串中得到版本号，同时一定要注意转换成double类型，因为结构体中定义的是double类型
			o_head.ver = str2num(buff, 0, 9);
			//从字符串中得到观测值类型，例如M就代表混合观测值
			strncpy(o_head.type, buff + 20, 30);
			continue;
		}
		//获取粗略坐标X,Y,Z
		else if (strstr(lable, "APPROX POSITION XYZ"))
		{
			o_head.approx_x = str2num(buff, 0, 14);
			o_head.approx_y = str2num(buff, 0 + 14, 14);
			o_head.approx_z = str2num(buff, 0 + 14 + 14, 14);
			continue;
		}
		//获取观测值数目与类型数据
		else if (strstr(lable, "SYS / # / OBS TYPES"))
		{
			o_head.obs_type_num[num] = (int)str2num(buff, 4, 2);
			if (o_head.obs_type_num[num] <= 13)
			{
				for (i = 0; i < o_head.obs_type_num[num]; i++)
				{
					strncpy(&(o_head.obs_type[num][i]), buff + 4 * i+7, 3);
				}
			}
			else if (o_head.obs_type_num[num] > 13&&o_head.obs_type_num[num]<=26)
			{
				for (i = 0; i < 9; i++)
				{
					strncpy(&(o_head.obs_type[num][3*i]), buff + 4 * i+7, 3);
				}
				fgets(buff, MAXRINEX, fp_obs);
				for (i = 0; i < o_head.obs_type_num[num] - 13; i++)
				{
					strncpy(&(o_head.obs_type[num][3*i + 13*3]), buff + 4 * i+7, 3);
				}
			}
			else if (o_head.obs_type_num[num] > 26)
			{
				for (i = 0; i < 13; i++)
				{
					strncpy(&(o_head.obs_type[num][3 * i]), buff + 4 * i + 7, 3);
				}
				fgets(buff, MAXRINEX, fp_obs);
				for (i = 0; i < o_head.obs_type_num[num] - 13; i++)
				{
					strncpy(&(o_head.obs_type[num][3 * i + 13*3]), buff + 4 * i + 7, 3);
				}
				fgets(buff, MAXRINEX, fp_obs);
				for (i = 0; i < o_head.obs_type_num[num] - 26; i++)
				{
					strncpy(&(o_head.obs_type[num][3 * i + 26 * 3]), buff + 4 * i + 7, 3);
				}
			}
			num = num++;
		}
		//头文件结束标志
		else if (strstr(lable, "END OF HEADER"))
			break;
	}
	//while (fgets(buff, MAXRINEX, fp_obs))
	//{
	//	//这o文件有两行比较奇怪
	//	if (strstr(buff, "                            4  1"))
	//	{
	//		fgets(buff, MAXRINEX, fp_obs);
	//		fgets(buff, MAXRINEX, fp_obs);
	//	}
	//	//按照格式将历元参考时间依次存入，年需+2000
	//	//除秒以外，均转换成整型
	//	o_epoch[n].y = (int)str2num(buff, 2, 4);
	//	o_epoch[n].m = (int)str2num(buff, 7, 2);
	//	o_epoch[n].d = (int)str2num(buff, 10, 2);
	//	o_epoch[n].h = (int)str2num(buff, 13, 2);
	//	o_epoch[n].min = (int)str2num(buff, 16, 2);
	//	o_epoch[n].sec = str2num(buff, 19, 10);
	//	o_epoch[n].p_flag = (int)str2num(buff, 31, 1);
	//	//输入卫星数
	//	o_epoch[n].sat_num = str2num(buff, 33, 2);
	//	if (n == 2892)
	//	{
	//		int a = 0;
	//	}
	//	int q = 0;
	//	//对一块历元中的i个卫星进行数据读取
	//	for (i = 0; i < o_epoch[n].sat_num; i++)
	//	{
	//		fgets(buff, MAXRINEX, fp_obs);
	//		strncpy(&o_epoch[n].sat_prn[3 * i], buff, 1);
	//		strncpy(&o_epoch[n].sat_prn[3 * i + 1], buff+1, 1);
	//		strncpy(&o_epoch[n].sat_prn[3 * i + 2], buff+2, 1);
	//		//if (o_epoch[n].sat_prn[3 * i] == 'C')
	//		//{
	//		//	//C伪距
	//		//	for (int j = 0; j < 8; j++)
	//		//	{
	//		//		file_read.observation[n][q][j] = str2num(buff, 4+16 * j, 16);
	//		//	}
	//		//	q++;
	//		//}
	//		//if (o_epoch[n].sat_prn[3 * i] == 'E')
	//		//{
	//		//	//C伪距
	//		//	for (int j = 0; j < 5; j++)
	//		//	{
	//		//		file_read.observation[n][q][j] = str2num(buff, 4 + 16 * j, 16);
	//		//	}
	//		//	q++;
	//		//}
	//		if (o_epoch[n].sat_prn[3 * i] == 'G')
	//		{
	//			//C伪距
	//			for (int j = 0; j < 6; j++)
	//			{
	//				file_read.observation[n][q][j] = str2num(buff, 4 + 16 * j, 16);
	//			}
	//			q++;
	//		}
	//		//else if (o_epoch[n].sat_prn[3 * i] == 'I')
	//		//{
	//		//	//C伪距
	//		//	for (int j = 0; j < 1; j++)
	//		//	{
	//		//		file_read.observation[n][q][j] = str2num(buff, 4 + 16 * j, 16);
	//		//	}
	//		//	q++;
	//		//}
	//		//else if (o_epoch[n].sat_prn[3 * i] == 'J')
	//		//{
	//		//	//C伪距
	//		//	for (int j = 0; j < 4; j++)
	//		//	{
	//		//		file_read.observation[n][q][j] = str2num(buff, 4 + 16 * j, 16);
	//		//	}
	//		//	q++;
	//		//}
	//		//else if (o_epoch[n].sat_prn[3 * i] == 'R')
	//		//{
	//		//	//C伪距
	//		//	for (int j = 0; j < 4; j++)
	//		//	{
	//		//		file_read.observation[n][q][j] = str2num(buff, 4 + 16 * j, 16);
	//		//	}
	//		//	q++;
	//		//}
	//		//else if (o_epoch[n].sat_prn[3 * i] == 'S')
	//		//{
	//		//	//C伪距
	//		//	for (int j = 0; j < 1; j++)
	//		//	{
	//		//		file_read.observation[n][i][j] = str2num(buff, 4 + 16 * j, 16);
	//		//	}
	//		//}
	//	}
	//	n++;

	//}
}

void file_read::read_nfile(vector<struct navi_body>& n_body,int col_num,FILE* f_nav, double* iono)
{
	char buff[MAXRINEX];
	char buff2[3];
	char* label = buff + 60;
	int j = 0;
	for (int i = 0; i < col_num - 1; i++)
	{
		if (strstr(label, "IONOSPHERIC CORR"))
		{
			if (strstr(buff, "GPSA"))
			{
				for (int q = 0; q < 4; q++)
				{
				    iono[q] = str2num(buff, 6 + 12 * q, 12);
				}
			}
			else if (strstr(buff, "GPSB"))
			{
				for (int q = 0; q < 4; q++)
				{
					iono[q+4] = str2num(buff, 6 + 12 * q, 12);
				}
			}
		}
		fgets(buff, MAXRINEX, f_nav);
	}
	while (fgets(buff,MAXRINEX,f_nav))
	{
		//获取卫星PRN号和历元时间
		string prn;
		prn.push_back(*buff);
		if (prn == "G")
		{
           n_body[j].PRN = prn+buff[1]+buff[2];
		}
		/*else if (prn == "E")
		{
		   n_body[j].PRN = prn + buff[1] + buff[2];
		}
		else if (prn == "J")
		{
			n_body[j].PRN = prn + buff[1] + buff[2];
		}*/
		else
		{
			continue;
		}
		n_body[j].toc_y = str2num(buff, 4, 4);
		n_body[j].toc_m = str2num(buff, 9, 2);
		n_body[j].toc_d = str2num(buff, 12, 2);
		n_body[j].toc_h = str2num(buff, 15, 2);
		n_body[j].toc_min = str2num(buff, 18, 2);
		n_body[j].toc_sec = str2num(buff, 21, 2);
		//获取TOC
		for (int i = 0; i < 3; i++)
		{
				n_body[j].TOC[i] = str2num(buff, 23 + 19 * i, 19);	
		}
		//获取主要数据
		for (int i = 0; i < 6; i++) {
			fgets(buff, MAXRINEX, f_nav);
			for (int m = 0; m < 4; m++) {
                n_body[j].sat_data[i][m] = str2num(buff, 4 + 19 * m, 19);
			}
		}
		//获取最后两个（没用
		fgets(buff, MAXRINEX, f_nav);
		for(int i=0;i<2;i++) n_body[j].sat_data_else[i]= str2num(buff, 4 + 19 * i, 19);
		j++;
	}
}

//获取N文件头文件行数和历元数
void file_read::get_head_nav_date(FILE* f_nav, int* head_num, int* n_epoch_num)
{
	char buff[MAXRINEX] = { 0 };
	char *label = buff + 60;
	int n = 0;
	while (fgets(buff,MAXRINEX,f_nav))
	{
		if (strstr(label, "END OF HEADER"))
		{
			*head_num = n+2;
		}
		else if(str2num(buff,1,2)>0)
		{
			*n_epoch_num += 1;
		}
		n++;
	}
}

void file_read::file_read::read_ion(FILE* ion, double* iono)
{
	char buff[MAXRINEX];
	char* label = buff + 60;
	while (fgets(buff,MAXRINEX,ion))
	{
		if (strstr(label, "ION ALPHA"))
		{
			for (int i = 0; i < 4; i++)
			{
				iono[i] = str2num(buff, 3+12*i, 12);
			}
		}
		else if (strstr(label, "ION BETA"))
		{
			for (int i = 0; i < 4; i++)
			{
				iono[i+4] = str2num(buff, 3 + 12 * i, 12);
			}
		}
	}
}


vector<vector <caculate_pos>> file_read::nbody2calculate_pos(vector<vector<navi_body>>& n_body, vector<vector<caculate_pos>>& ca)
{
	//将所有n_body的数据赋给ca
	for (int k = 0; k < ca.size(); k++)
	{
		for (int m = 0; m < numm; m++)
		{
			ca[k][m].PRN = n_body[k][m].PRN;
			for (int i = 0; i < 3; i++) {
				ca[k][m].toc[i] = n_body[k][m].TOC[i];
			}
			for (int i = 0; i < 6; i++) {
				for (int j = 0; j < 4; j++) {
					ca[k][m].satlite_data[i][j] = n_body[k][m].sat_data[i][j];
				}
			}
			for (int i = 0; i < 2; i++) {
				ca[k][m].satlite_data_else[i] = n_body[k][m].sat_data_else[i];
			}
			ca[k][m].toc_y = n_body[k][m].toc_y;
			ca[k][m].toc_m = n_body[k][m].toc_m;
			ca[k][m].toc_d = n_body[k][m].toc_d;
			ca[k][m].toc_h = n_body[k][m].toc_h;
			ca[k][m].toc_min = n_body[k][m].toc_min;
			ca[k][m].toc_sec = n_body[k][m].toc_sec;
		}
	}
	return ca;
}

void file_read::n_body2n_body(navi_body& n_body1, navi_body& n_body2)
{
	//传入所有N文件数据
	n_body1.PRN = n_body2.PRN;
	for (int i = 0; i < 3; i++) {
		n_body1.TOC[i] = n_body2.TOC[i];
	}
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 4; j++) {
			n_body1.sat_data[i][j] = n_body2.sat_data[i][j];
		}
	}
	for (int i = 0; i < 2; i++) {
		n_body1.sat_data_else[i] = n_body2.sat_data_else[i];
	}
	 n_body1.toc_y = n_body2.toc_y;
	 n_body1.toc_m= n_body2.toc_m;
	 n_body1.toc_d = n_body2.toc_d;
	 n_body1.toc_h = n_body2.toc_h;
	 n_body1.toc_min = n_body2.toc_min;
	 n_body1.toc_sec = n_body2.toc_sec;
}


double file_read::get_obs_L1(file_read fr, int col,int num)
{
	return fr.observation[num][col][1];
}

//将字符串转换为浮点数,i起始位置，n输入多少个字符
double file_read::str2num(const char* buff, int i, int n)
{
	double value = 0.0;
	char str[256] = { 0 };
	char* p = str;
	//当出现以下三种情况报错，返回0.0
	//1.起始位置<0
	//2.读取字符串个数<i
	//3.str里面存放的字节数<n
	if (i < 0 || (int)strlen(buff) < i || (int)sizeof(str) - 1 < n)
	{
		return 0.0;
	}
	for (buff += i; *buff && --n >= 0; buff++)
	{
		//三目操作符：D和d为文件中科学计数法部分，将其转换成二进制能读懂的e
		*p++ = ((*buff == 'D' || *buff == 'd') ? 'e' : *buff);
	}
	*p = '\0';
	//三目操作符，将str中存放的数以格式化读取到value中。
	return sscanf(str, "%lf", &value) == 1 ? value : 0.0;
}

int file_read::get_epoch_num(FILE* fp_obs,int* head_o_num)
{
	int n = 0;//记录历元数
	int satnum = 0;//记录每个历元的卫星数
	char flag;//存放卫星标志符号'G'
	char buff[MAXRINEX];//存放读取的字符串
	char* label = buff + 60;
	while (fgets(buff, MAXRINEX, fp_obs))
	{
		*head_o_num+=1;
		if (strstr(label, "END OF HEADER"))
		{
			
			break;
		}
	}
	while (fgets(buff, MAXRINEX, fp_obs))
	{
		satnum = (int)str2num(buff, 33, 2);
		//找历元数
		if (satnum > 0)
		{
			fgets(buff, MAXRINEX, fp_obs);
			strncpy(&flag, buff, 1);
			if (flag == 'G' || flag == 'E' || flag == 'R' || flag == 'C' || flag == 'I' || flag == 'J' || flag == 'S')
			{
				n++;
			}

		}
	}
	return n;
}

