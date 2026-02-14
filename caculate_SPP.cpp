#include "caculate_SPP.h"
#include<iostream>
#include<Eigen/Dense>
#include<numeric>
#define C 299792458
#define pi 3.1415926535897932384626433832795028841971
#define FE_WGS84 (1.0/298.257223563)
#define RE_WGS84 6378137.0
#define OMGE        7.2921151467E-5 
#define n_num 3
#define n_num2 0
#define fre_1 pow(1227.60,2)
#define fre_2 pow(1575.42,2)
using namespace std;
using namespace Eigen;


void caculate_SPP::caculate(vector<vector<caculate_pos>>& caa, file_read& fr, obs_epoch* o_epoch,double* ion, double X0, double Y0, double Z0, double apx, double apy, double apz, FILE* f_out, FILE* f_out2)
{
	for (int num = 0; num < size(caa); num++)
	{
		vector<caculate_pos>& ca = caa[num];
		int n = size(ca); // 获取卫星数
		int flag = 0;
		double P0; // 粗略坐标
		int countB = 0; // B矩阵行数
		double dtr; // 卫星钟差
		MatrixXd DOP(4, 4);
		for (int f = 0; f < 30; f++) // 最大迭代次数
		{
			for (int i = 0; i < n; i++) {
				P0 = sqrt(pow(ca[i].x - X0, 2) + pow(ca[i].y - Y0, 2) + pow(ca[i].z - Z0, 2)) + OMGE * (ca[i].x * Y0 - ca[i].y * X0) / C; // 粗略距离
				double pos[3];
				double r_pos[3] = { X0,Y0,Z0 };
				//将地心地固坐标系XYZ转为经纬高坐标
				ecef2pos(r_pos, pos);
				double sinp = sin(pos[0]), cosp = cos(pos[0]), sinl = sin(pos[1]), cosl = cos(pos[1]);
				MatrixXd E(3, 3);
				MatrixXd r_ma(3, 1);
				r_ma(0, 0) = ((ca[i].x - X0)) / P0;
				r_ma(1, 0) = ((ca[i].y - Y0)) / P0;
				r_ma(2, 0) = ((ca[i].z - Z0)) / P0;
				E(0, 0) = -sinl;      E(0, 1) = cosl;       E(0, 2) = 0.0;
				E(1, 0) = -sinp * cosl; E(1, 1) = -sinp * sinl; E(1, 2) = cosp;
				E(2, 0) = cosp * cosl;  E(2, 1) = cosp * sinl;  E(2, 2) = sinp;
				MatrixXd enu = E * r_ma;
				ca[i].azel[0] = pow(enu(0, 0), 2) + pow(enu(1, 0), 2) + pow(enu(2, 0), 2) < 1E-12 ? 0.0 : atan2(enu(0, 0), enu(1, 0));
				if (ca[i].azel[0] < 0.0) ca[i].azel[0] += 2 * pi;
				ca[i].azel[1] = asin(enu(2, 0));
				remove_outliers(ca, fr, num, apx, apy, apz);
				//
				if (i == ca[i].count&& fr.observation[num][i][n_num] != 0&& fr.observation[num][i][n_num2] != 0&&ca[i].azel[1]*180/pi>5) {
					countB++; // 计算B矩阵行数
				}
				else
				{
                    ca[i].count = -1;
				}
			}
			if (countB <= 3)
			{
				flag = 1;
				break;
			}
			// 使用 Eigen 库创建矩阵
			int qqqq = countB * 2;
			MatrixXd B(countB, 4); // 设计矩阵 B
			MatrixXd L(countB, 1); // 观测值向量 L
			int col1 = 0;
			for (int i = 0; i < size(ca); i++) {
				if (i == ca[i].count) {
					double eee[3];
					eee[0] = ca[i].x - X0; eee[1] = ca[i].y - Y0; eee[2] = ca[i].z - Z0;
					double p = sqrt(dot(eee, eee, 3));
					P0 = p + OMGE * (ca[i].x * Y0 - ca[i].y * X0) / C;// 粗略距离
					B(col1, 0) = ((-1) * (ca[i].x - X0)) / P0;
					B(col1, 1) = ((-1) * (ca[i].y - Y0)) / P0;
					B(col1, 2) = ((-1) * (ca[i].z - Z0)) / P0;
					B(col1, 3) = 1; // 添加一列
					double weight = 1.0 / (sin(ca[i].azel[1]) + 0.1);
					if (f == 0)
					{
                        dtr = 0; // 初始化接收机钟差
					}
					col1++;
				}
			}
			int col2 = 0;
			for (int i = 0; i < n; i++) {
				if (i == ca[i].count) {
					double pos[3];
					double r_pos[3] = { X0,Y0,Z0 };
					//将地心地固坐标系XYZ转为经纬高坐标
					ecef2pos(r_pos, pos);
					double eee[3];
					eee[0] = ca[i].x - X0; eee[1] = ca[i].y - Y0; eee[2] = ca[i].z - Z0;
					double p = sqrt(dot(eee, eee, 3));
					P0 = p + OMGE * (ca[i].x * Y0 - ca[i].y * X0) / C;
					double trop = 0;
					const double temp0 = 15.0; /* temparature at sea level */
					double hgt, pres, temp, e, z, trph, trpw;
					//改对流层（Saastamoinen 模型）
					if (pos[2] < -100.0 || 1E4 < pos[2] || ca[i].azel[1] <= 0)
					{
						trop = 0;
					}
					else
					{
						hgt = pos[2] < 0.0 ? 0.0 : pos[2];
						pres = 1013.25 * pow(1.0 - 2.2557E-5 * hgt, 5.2568);
						temp = temp0 - 6.5E-3 * hgt + 273.16;
						e = 6.108 * 0.7 * exp((17.15 * temp - 4684.0) / (temp - 38.45));

						//天顶角
						z = pi / 2.0 - ca[i].azel[1];
						//静力学延迟
						trph = 0.0022768 * pres / (1.0 - 0.00266 * cos(2.0 * pos[0]) - 0.00028 * hgt / 1E3) / cos(z);
						//湿延迟
						trpw = 0.002277 * (1255.0 / temp + 0.05) * e / cos(z);
						trop = trph + trpw;
					}
					//ca[i].satlite_data[5][2]是TGD，改正群延迟？，不太清楚
					double LL_0 = fr.observation[num][i][n_num];
					double LL_1 = fr.observation[num][i][n_num2];
					double LL = fre_1 * LL_0 / (fre_1 - fre_2) - fre_2 * LL_1 / (fre_1 - fre_2);
					//double LL_1 = fr.observation[num][i][n_num2] - ca[i].satlite_data[5][2] * C;
					 L(col2, 0) =LL - (P0 - C * ca[i].deltat + dtr + trop );
					 // 在构造 B 和 L 矩阵时计算权重
					//L(col2+countB, 0) = LL_1 - (P0 - C * ca[i].deltat + dtr + trop);
					col2++;
				}
			}
			// 在迭代循环内创建权重矩阵
			VectorXd weights(countB); // 权重向量
			int idx = 0;
			for (int i = 0; i < n; i++) {
				if (i == ca[i].count) {
					double el = ca[i].azel[1];
					weights(idx) = sin(el) * sin(el); // 计算权重
					idx++;
				}
			}

			DiagonalMatrix<double, Dynamic> W1 = weights.asDiagonal(); // 对角权重矩阵
			MatrixXd MaB = B.transpose() * W1 * B;
			MatrixXd MaL = B.transpose() * W1 * L;
			MatrixXd MaB_inv = MaB.ldlt().solve(MatrixXd::Identity(4, 4)); // (B^T * B)^-1

			// 最小二乘法求解坐标修正
			MatrixXd x = MaB_inv * MaL;

			X0 = x(0, 0) + X0; // 更新X坐标
			Y0 = x(1, 0) + Y0; // 更新Y坐标
			Z0 = x(2, 0) + Z0; // 更新Z坐标
			dtr += x(3, 0);
			// 判断是否收敛
			if (x.norm() < 0.01 &&x(0, 0) != 0 && x(1, 0) != 0 && x(2, 0) != 0) {
				DOP = MaB_inv; // DOP 矩阵
				break; // 收敛，跳出循环
			}
			countB = 0;
		}
		if (flag == 0)
		{
			// 计算位置精度因子（PDOP）
			double PDOP = sqrt(DOP(0, 0) + DOP(1, 1) + DOP(2, 2));

			// 输出结果
			int y = 0, m = 0, d = 0, h = 0, min = 0;
			double sec = 0;
			y = o_epoch[num].y;
			m = o_epoch[num].m;
			d = o_epoch[num].d;
			h = o_epoch[num].h;
			min = o_epoch[num].min;
			sec = o_epoch[num].sec;

			double RMS = sqrt((X0 - apx) * (X0 - apx) + (Y0 - apy) * (Y0 - apy) + (Z0 - apz) * (Z0 - apz));
			double x_rms = (X0 - apx);
			double y_rms=(Y0 - apy);
			double z_rms = (Z0 - apz);

			// 输出定位结果和精度
			fprintf(f_out, "year:%d,month:%d,day:%d,hour:%d,minute:%d,second:%f,X:%f,Y:%f,Z:%f,PDOP:%f,3DRMS:%f,RMSX:%f,RMSY:%f,RMSZ:%f\n", y, m, d, h, min, sec, X0, Y0, Z0, PDOP, RMS,x_rms,y_rms,z_rms);
			//X0 = apx, Y0 = apy, Z0 = apz;
			X0 = apx, Y0 = apy, Z0 = apz;
			if (h == 5 && min == 18 && sec == 0)
			{
				double a = 0;
			}
			//fprintf(f_out, "%f\n",RMS);
		}
		else
		{
			flag = 0;
			fprintf(f_out, "The number of effective satellites is less than four and the pseudo-range single point positioning cannot be carried out\n");
			X0 = 0, Y0 = 0, Z0 = 0;
		}
	}
}

void caculate_SPP::ecef2pos(const double* r, double* pos)
{
	double e2 = FE_WGS84 * (2.0 - FE_WGS84), r2 = pow(r[0],2)+pow(r[1],2), z, zk, v = RE_WGS84, sinp;

	for (z = r[2], zk = 0.0; fabs(z - zk) >= 1E-4;) {
		zk = z;
		sinp = z / sqrt(r2 + z * z);
		v = RE_WGS84 / sqrt(1.0 - e2 * sinp * sinp);
		z = r[2] + v * e2 * sinp;
	}
	pos[0] = r2 > 1E-12 ? atan(z / sqrt(r2)) : (r[2] > 0.0 ? pi / 2.0 : -pi / 2.0);
	pos[1] = r2 > 1E-12 ? atan2(r[1], r[0]) : 0.0;
	pos[2] = sqrt(r2 + z * z) - v;
}
double caculate_SPP::dot(const double* a, const double* b, int n)
{
	double c = 0.0;

	while (--n >= 0) c += a[n] * b[n];
	return c;
}
void caculate_SPP::remove_outliers(vector<caculate_pos>& ca, file_read& fr, int num, double X0, double Y0, double Z0) {
	vector<double> pseudo_ranges;
	for (int i = 0; i < ca.size(); i++) {
		if (fr.observation[num][i][n_num] != 0 && fr.observation[num][i][n_num2] != 0) {
			double P = sqrt(pow(ca[i].x - X0, 2) + pow(ca[i].y - Y0, 2) + pow(ca[i].z - Z0, 2));
			pseudo_ranges.push_back(P);
		}
	}

	// 计算均值和标准差
	double mean = accumulate(pseudo_ranges.begin(), pseudo_ranges.end(), 0.0) / pseudo_ranges.size();
	double variance = 0.0;
	for (double P : pseudo_ranges) variance += pow(P - mean, 2);
	double sigma = sqrt(variance / pseudo_ranges.size());

	// 剔除粗差
	for (int i = 0; i < ca.size(); i++) {
		double P = sqrt(pow(ca[i].x - X0, 2) + pow(ca[i].y - Y0, 2) + pow(ca[i].z - Z0, 2));
		if (abs(P - mean) > 3 * sigma) {
			ca[i].count = -1;
		}
	}
}
