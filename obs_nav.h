typedef struct {
	int time;
	double sec;
}g_time;//时间系统定义

typedef struct {
	g_time time;//GPST
	char sat, rcv;//卫星号、接收机号
	int SNR[3];//信噪比
	char LLI[3];//周跳
	char code[3];//码
	double L[3];//载波
	double P[3];//伪距
	float D[3];//多普勒测量值
}obsd;

typedef struct {
	int n, nmax;//观测数据数目
	obsd* data;
}obs;//观测值

typedef struct{
	int sat;//卫星号
	int iode, iodc;
	int sva;
	int svh;
	int week;//gps周
	int code;//码
	int flag;//GPS:看是什么码L1/L2/P，BDS看是IGSO/MEO
	g_time toe, toc, ttr;
	double A, e, i0, OMG0, omg, M0, deln, OMGd, idot;//卫星轨道参数
	double crc, crs, cuc, cus, cic, cis;
	double toes;
	double fit;
	double f0, f1, f2;//卫星钟差参数（估计粗值
	double tgd[6];//卫星端硬件延迟（群延迟）：GPS：tgd[0]=TGD；北斗：tgd[0]=TGD_B1I ,tgd[1]=TGD_B2I/B2b,tgd[2]=TGD_B1Cp；
	                                                               //tgd[3]=TGD_B2ap,tgd[4]=ISC_B1Cd   ,tgd[5]=ISC_B2ad
}eph;

typedef struct {
	int n, nmax;//广播星历数目
	int n_bds, nmax_bds;//北斗数目

};