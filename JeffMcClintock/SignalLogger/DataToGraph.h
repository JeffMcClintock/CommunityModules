#pragma once
#include <vector>
#include "Drawing.h"

// An open polyline through the points.
inline GmpiDrawing::PathGeometry DataToGraph(GmpiDrawing::Graphics& g, const std::vector<GmpiDrawing::Point>& inData)
{
	auto geometry = g.GetFactory().CreatePathGeometry();
	auto sink = geometry.Open();

	bool first = true;
	for (const auto& p : inData)
	{
		if (first)
		{
			sink.BeginFigure(p);
			first = false;
		}
		else
		{
			sink.AddLine(p);
		}
	}

	sink.EndFigure(GmpiDrawing::FigureEnd::Open);
	sink.Close();

	return geometry;
}
