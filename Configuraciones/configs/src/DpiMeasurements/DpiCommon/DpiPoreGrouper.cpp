#include "DpiPoreGrouper.h"

bool DpiPoreGrouper::groupPores()
{
	//agrupar poros de la lista de candidatos
	for (int ncandidate = 0;ncandidate < mNebulaCandidates.length()-2;ncandidate++)
	{
		DpiNebula newNebula;
		DpiPore candidate = mNebulaCandidates.at(ncandidate);
		newNebula.addPoreToNebula(candidate);
		for(int ncomparedPore = mNebulaCandidates.length()-1;ncomparedPore > ncandidate;ncomparedPore--)
		{
			DpiPore comparedPore = mNebulaCandidates.at(ncomparedPore);
			QPointF candidateCOG = candidate.getCenterOfGravity();
			QPointF comparedPoreCOG = comparedPore.getCenterOfGravity();
			double distance = sqrt((candidateCOG.x()-comparedPoreCOG.x())*(candidateCOG.x()-comparedPoreCOG.x())+(candidateCOG.y()-comparedPoreCOG.y())*(candidateCOG.y()-comparedPoreCOG.y()));
			if(distance<mPoreDistance)
			{
				newNebula.addPoreToNebula(comparedPore);
				mNebulaCandidates.removeAt(ncomparedPore);
			}
		}
		if(newNebula.getNumNebulaPores()>1)
		{
			newNebula.calculateNebulaParameters();
			mNebulae.append(newNebula);

		}
	}
}
