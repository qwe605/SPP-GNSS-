#pragma once
#include <string>
#include <string.h>
#include "caculate_pos.h"
#include<vector>
using namespace std;

class file_read
{
public:
	//构造函数的重载
	file_read(){}
	file_read(string ofile_path, string nfile_path)
	{
		this->ofile_path = ofile_path;
		this->nfile_path = nfile_path;
	}
	//读取o文件、n文件和电离层文件的函数
	void read_ohfile(struct obs_head& o_head, struct obs_epoch* o_epoch, string broadcast_file, file_read& file_read);
	void read_nfile(vector<struct navi_body>& n_body, int col_num,FILE* f_nav, double* iono);
	void get_head_nav_date(FILE* nav, int* head_num, int* n_epoch_num);
	void read_ion(FILE* ion, double* iono);

	//将n文件结构体的数据传入caculate_pos中
	vector<vector<caculate_pos>> nbody2calculate_pos(vector<vector<navi_body>>& n_body,vector<vector<caculate_pos>>& ca);

	void n_body2n_body(struct navi_body& n_body1, struct navi_body& n_body2);


	//获取伪距
	double get_obs_L1(file_read fr, int col,int num);

	//将读到的数据转换为double类型，第i个到i+n个
	double str2num(const char* buff, int i, int n);
	//获取o文件历元数
	int get_epoch_num(FILE* f_obs,int* head);
	//o文件数据
    double observation[3000][80][32];
	//卫星号
	vector<int> sat_num;
private:
	string ofile_path;
	string nfile_path;
	
};
//o文件头文件结构体
typedef struct obs_head {
	double ver;//rinex文件版本号
	char type[30];//文件类型
	double approx_x;//测站大约位置
	double approx_y;
	double approx_z;
	int obs_type_num[7];//观测值类型总数
	char obs_type[7][128];//观测值类型,这里的可以用比28大的，确保比观测值类型的两倍大就行
	double interval;//观测值间隔
	int f_y;//第一个观测值记录的时刻
	int f_m;
	int f_d;
	int f_h;
	int f_min;
	double f_sec;
	char t_sys[5];//时间系统
};
//o文件每个历元数据结构体
typedef struct obs_epoch{
	int y;//当前观测历元时刻
	int m;
	int d;
	int h;
	int min;
	double sec;
	int p_flag;//历元标志？
	int sat_num;//当前历元卫星数
	char sat_prn[80*3];//字符数组存储卫星prn号
}obs_epoch, * pobs_epoch;
//n文件结构体
typedef struct navi_body{
	//卫星PRN号
	string PRN;
	//卫星钟数据
	double TOC[3];
	//n文件主体数据
	double sat_data[6][4];
	//n文件最后一行的两个数（没用
	double sat_data_else[2];

	//TOC时刻（N文件时刻
	int toc_y;
	int toc_m;
	int toc_d;
	int toc_h;
	int toc_min;
	double toc_sec;
};
