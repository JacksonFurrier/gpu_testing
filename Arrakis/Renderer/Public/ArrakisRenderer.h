#pragma once

#include "Renderer/export.h"

class ArrakisRHIContext;

extern ARRAKISRENDERER_EXPORT void StartRenderJobs(ArrakisRHIContext* aContext);
extern ARRAKISRENDERER_EXPORT void QuitRenderJobs();