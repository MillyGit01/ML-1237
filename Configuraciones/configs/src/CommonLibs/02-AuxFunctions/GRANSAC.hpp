#pragma once

#pragma GCC push_options
#pragma GCC optimize ("O3")

#include <iostream>
#include <cmath>
#include <string>
#include <random>
#include <memory>
#include <algorithm>
#include <vector>
#include <omp.h>

#include "GRANSAC_AbstractModel.hpp"

#define SWAP(a,b,aux)  (aux)=(a); (a)=(b); (b)=(aux);
#define RAND_BETWEEN(a,b) ((a)+std::rand()%((b)-(a)+1))
#define MY_MAX(a,b) ((a)>=(b) ? (a) : (b))
#define MY_MIN(a,b) ((a)<=(b) ? (a) : (b))

namespace GRANSAC
{
	// T - AbstractModel
	template <class T, int t_NumParams>
	class RANSAC
	{
	private:
		std::vector<std::shared_ptr<AbstractParameter>> m_Data; // All the data

		std::vector<std::shared_ptr<T>> m_SampledModels; // Vector of all sampled models
		std::shared_ptr<T> m_BestModel; // Pointer to the best model, valid only after Estimate() is called
		std::vector<std::shared_ptr<AbstractParameter>> m_BestInliers;

		int m_MaxIterations; // Number of iterations before termination
        int m_nMinPoints; // Minimum number of points to consider converged
		VPFloat m_Threshold; // The threshold for computing model consensus
		VPFloat m_BestModelScore; // The score of the best model
		int m_BestModelIdx;

		std::vector<std::mt19937> m_RandEngines; // Mersenne twister high quality RNG that support *OpenMP* multi-threading

	public:
		RANSAC(void)
		{
			int nThreads = std::max(1, omp_get_max_threads());
//			std::cout << "[ INFO ]: Maximum usable threads: " << nThreads << std::endl;
			for (int i = 0; i < nThreads; ++i)
			{
				std::random_device SeedDevice;
				m_RandEngines.push_back(std::mt19937(SeedDevice()));
			}

			Reset();
        }

        virtual ~RANSAC(void) {}

		void Reset(void)
		{
			// Clear sampled models, etc. and prepare for next call. Reset RANSAC estimator state
			m_Data.clear();
			m_SampledModels.clear();

			m_BestModelIdx = -1;
			m_BestModelScore = 0.0;
        }

        void Initialize(VPFloat Threshold, int MaxIterations,int minPoints)
		{
			m_Threshold = Threshold;
			m_MaxIterations = MaxIterations;
            m_nMinPoints=minPoints;
            std::srand(55) ; //time(NULL));
        }

        std::shared_ptr<T> GetBestModel(void) { return m_BestModel; }
        const std::vector<std::shared_ptr<AbstractParameter>>& GetBestInliers(void) { return m_BestInliers; }

		bool Estimate(const std::vector<std::shared_ptr<AbstractParameter>> &Data)
		{
			if (Data.size() <= t_NumParams)
			{
				std::cerr << "[ WARN ]: RANSAC - Number of data points is too less. Not doing anything." << std::endl;
				return false;
			}

			m_Data = Data;
			int DataSize = m_Data.size();
			std::uniform_int_distribution<int> UniDist(0, int(DataSize - 1)); // Both inclusive

			std::vector<VPFloat> InlierFractionAccum(m_MaxIterations);
			std::vector<std::vector<std::shared_ptr<AbstractParameter>>> InliersAccum(m_MaxIterations);
			m_SampledModels.resize(m_MaxIterations);

			int nThreads = std::max(1, omp_get_max_threads());
            omp_set_dynamic(0); // Explicitly disable dynamic teams
            omp_set_num_threads(nThreads);
#pragma omp parallel for
			for (int i = 0; i < m_MaxIterations; ++i)
			{
				// Select t_NumParams random samples
				std::vector<std::shared_ptr<AbstractParameter>> RandomSamples(t_NumParams);
				std::vector<std::shared_ptr<AbstractParameter>> RemainderSamples = m_Data; // Without the chosen random samples

                if (true) // i<m_MaxIterations/2) // (i<nThreads)         // For the 1st trials, use expected good values
                {
                    std::shared_ptr<AbstractParameter> aux;
                    int i1=RAND_BETWEEN(0,DataSize-1),
                        i2=MY_MAX(i1-150,0),
                        i3=MY_MIN(i1+150,DataSize-1);

                    SWAP(RemainderSamples.at(i1),RemainderSamples.at(0),aux);
                    SWAP(RemainderSamples.at(i2),RemainderSamples.at(1),aux);
                    SWAP(RemainderSamples.at(i3),RemainderSamples.at(2),aux);
                }
                else
                    std::shuffle(RemainderSamples.begin(), RemainderSamples.end(), m_RandEngines[omp_get_thread_num()]); // To avoid picking the same element more than once
				std::copy(RemainderSamples.begin(), RemainderSamples.begin() + t_NumParams, RandomSamples.begin());
				//RemainderSamples.erase(RemainderSamples.begin(), RemainderSamples.begin() + t_NumParams); // Remove the model data points from consideration. 2018: Turns out this is not a good idea

				std::shared_ptr<T> RandomModel = std::make_shared<T>(RandomSamples);

				// Check if the sampled model is the best so far
				std::pair<VPFloat, std::vector<std::shared_ptr<AbstractParameter>>> EvalPair = RandomModel->Evaluate(RemainderSamples, m_Threshold);
				InlierFractionAccum[i] = EvalPair.first;
				InliersAccum[i] = EvalPair.second;

				// Push back into history. Could be removed later
				m_SampledModels[i] = RandomModel;

                if (InlierFractionAccum[i]*DataSize>=m_nMinPoints)
                {
//                    m_MaxIterations=i+1;      // STOP if enough points found
                }
			}

//            std::cerr << "ITERATIONS NEEDED: " << m_MaxIterations << std::endl;

			for (int i = 0; i < m_MaxIterations; ++i)
			{
				if (InlierFractionAccum[i] > m_BestModelScore)
				{
					m_BestModelScore = InlierFractionAccum[i];
                    m_BestModelIdx = i;
					m_BestModel = m_SampledModels[i];
					m_BestInliers = InliersAccum[i];
				}
			}

			//std::cerr << "BestInlierFraction: " << m_BestModelScore << std::endl;

//			Reset();

			return true;
        }

        int GetIterations() const { return m_MaxIterations; }
        int GetInliersCount() const { return m_BestInliers.size(); }
	};


} // namespace GRANSAC

#pragma GCC pop_options
