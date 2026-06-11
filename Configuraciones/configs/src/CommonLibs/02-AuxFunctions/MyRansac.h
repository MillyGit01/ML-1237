#ifndef MYRANSAC_H
#define MYRANSAC_H

#include <QVector>

// https://es.wikipedia.org/wiki/RANSAC


/*
Parametros entrada
data - un conjunto de puntos (inicialmente la imagen completa)
model - un modelo al que se tienen que ajustar los valores de data (en este caso una recta)
n - minimo numero de valores de "data" necesarios para definir el modelo (en en este caso 6)
k - maximo numero de iteraciones permitidas en el algoritmo
t - valor umbral de distancia para que un punto de data se considere que encaja en el modelo
d - numero minimo de puntos que tienen que estar cerca para asegurar que los datos del modelo inicial encajan
Se devuelve:
bestfit - conjunto que de datos que mejor encaja en el modelo (o NULL si no hay ninguna coincidencia rezonable)


interaciones = 0
bestfit = null
besterr = algo muy grande
while iteraciones < k {
	maybeinliers = n valores aleatorios elegidos de data
	maybemodel = parametros del modelo ajustados a maybeinliers
	alsoinliers = set vacio
	for cada punto en "data" pero no en "maybeinliers" {
		if un punto se ajusta a "maybemodel" con un error menor de "t"
			 añadir el punto a "alsoinliers"
	}
	if el numero de elementos es "alsoinliers" is > d {
		% implica que se ha encontrado un buen modelo
		% hay que comprobar como de bueno es
		bettermodel = parametros del modelo ajustados a todos los puntos en "maybeinliers" y "alsoinliers".
		thiserr = una medida de como de bien encaja el modelo en los puntos
		if thiserr < besterr {
			bestfit = bettermodel
			besterr = thiserr
		}
	}
	incrementar iteraciones
}
return bestfit
*/

template <class T>
class MyRansac
{
	protected:
		int n_model_params,n_points_for_model,n_total_points;
		// n_model_params= n
		// n_points_for_model= n valores aleatorios elegidos de data
		// n_total_points= data
		QVector<double> best_model,fit_model;
		// best_model= bestfit
		// fit_model= maybemodel
		QVector<T> inliers;
		QVector<int> maybe_inliers,also_inliers,not_inliers;
		// maybe_inliers= maybeinliers
		// also_inliers= alsoinliers
		// not_inliers= the rest of points
		double err;
		// err= besterr
	public:
		MyRansac(int i_n_model_params,int i_n_points_for_model) :
			n_model_params(i_n_model_params),
			n_points_for_model(i_n_points_for_model),
			best_model(i_n_model_params),
			fit_model(i_n_model_params),
			maybe_inliers(i_n_points_for_model)
		{
		}


		// Tiene como parametros de entrada todos los puntos (imagen completa), k, t y un limite que hace que (?)

		bool Run(const QVector<T>& all_points,int n_max_iterations,double max_err_for_inlier,int stop_when_best_count_greater_than=-1)
		{
			n_total_points=all_points.size();
			if (n_total_points<n_points_for_model) //si la imagen es mas pequeña que el numero de puntos que define el modelo -> error
				return false;
			inliers.reserve(n_total_points);
			also_inliers.reserve(n_total_points);
			not_inliers.reserve(n_total_points);

			inliers.clear();

			int best_count=0;
			double cur_err;

			if (stop_when_best_count_greater_than<0)
				stop_when_best_count_greater_than=n_total_points;
			srand(0);       // TODO: remove, only for debugging

			for (int i=0,i_total=0;i<n_max_iterations && i_total<n_max_iterations*100;i_total++)    // Don't try forever if good models are not found
			{
				SelectRandom();
				if (FitModel(maybe_inliers))
				{
					also_inliers.clear();
					const double* ptFit=fit_model.constData();
					for (int j=0;j<not_inliers.count();j++)
					{
						cur_err=ErrFun(all_points[not_inliers[j]],ptFit);
						if (cur_err<=max_err_for_inlier)
						{
							also_inliers.append(not_inliers[j]);
						}
					}
					if (maybe_inliers.count()+also_inliers.count()>=best_count)
					{
						best_model=fit_model;
						best_count=maybe_inliers.count()+also_inliers.count();
						inliers.clear();
						for (int j=0;j<maybe_inliers.count();j++)
							inliers.append(all_points[maybe_inliers[j]]);
						for (int j=0;j<also_inliers.count();j++)
							inliers.append(all_points[also_inliers[j]]);

						if (best_count>=stop_when_best_count_greater_than)
							break;
					}
					i++; // Only if the model was good
				}
			}
			return true;
		}

	protected:
		virtual bool FitModel(const QVector<int>& point_indexes)=0;
		//    virtual double ErrFun(const T& point,const QVector<double>& model)=0;
		virtual double ErrFun(const T& point,const double* modelParamsPtr)=0;
		inline int RandomBetween(int lower_incl,int upper_excl)
		{
			return rand()%(upper_excl-lower_incl)+lower_incl;
		}

		virtual QVector<int> SelectRandomOverloaded()
		{
			QVector<int> random_points(n_points_for_model);
			bool bad_selection;

			for (int i=0;i<n_points_for_model;i++)
			{
				bad_selection=true;
				while (bad_selection)
				{
					bad_selection=false;
					random_points[i]=RandomBetween(0,n_total_points);
					for (int j=0;j<i;j++)
					{
						if (random_points[j]==random_points[i])
						{
							bad_selection=true;
							break;
						}
					}
				}
			}

			return random_points;
		}

	private:
		void SelectRandom()
		{
			QVector<int> random_points=SelectRandomOverloaded();
			for (int i=0;i<n_points_for_model;i++)
				maybe_inliers[i]=random_points[i];
			not_inliers.clear();
			for (int j=0;j<n_total_points;j++)
			{
				if (! random_points.contains(j))
					not_inliers.append(j);
			}
		}
};

#endif // MYRANSAC_H
