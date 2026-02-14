#include"caculate_pos.h"
#include"file_read.h"
using namespace std;
class caculate_SPP
{
public:
	caculate_SPP() {}

	void caculate(vector<vector <caculate_pos>>& ca, file_read& fr, obs_epoch* o_epoch,double* ion,double X0, double Y0, double Z0, double apx, double apy, double apz,FILE* f_out , FILE* f_out2);
	void ecef2pos(const double* r, double* pos);
	double dot(const double* a, const double* b, int n);
	void remove_outliers(vector<caculate_pos>& ca, file_read& fr, int num, double X0, double Y0, double Z0);
private:
	double X;
	double Y;
	double Z;
	double DOP;
	//Vector4d x_est;     // 状态估计: [X, Y, Z, dtr]
	//Matrix4d P_est;     // 状态协方差矩阵
	//Matrix4d Q;         // 过程噪声协方差
	//MatrixXd R;         // 观测噪声协方差（动态调整）
	//double adaptive_factor; // 自适应因子
};
