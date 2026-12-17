#include "library.h"

#include <iostream>

#include "PluginAPI.h"
#include <cmath>
#include <ameas.h>

class epsilonmeas : public meas
{
public:
    double takemeas(neighborstype* ns, const params& ps) override
    {
        return ((double)edgecnt(ns->g))/((double)ns->g->dim);
    }
    double takemeas( const int idx, const params& ps )  override {
        return takemeas((*rec->nsptrs)[idx],ps);
    }
    epsilonmeas(mrecords* recin) : meas(recin,"epsilonm","epsilon = |E|/|V|") {}
};


PLUGIN_EXPORT
void register_plugin(PameasContext& ctx) {
    ctx.measFactory.registerClass<epsilonmeas>();
}
