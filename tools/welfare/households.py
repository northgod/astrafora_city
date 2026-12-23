"""Fictional population scenarios, with events, prevalence and beds kept separate.
Reproducible draws of independent representative years, at monthly resolution.
All population rates below are design choices for the story.
"""
import numpy as np
from math import ceil

POPS = (203000, 380000, 123000, 70000)
CAP = 8
YEARS = 10000

def children(pop, risk=1.0, family=1.0):
    # Steady cohorts aged 0..17. All enter age zero with two living parents.
    # once = one living parent, none = neither parent living.
    cohort = pop*.24/18
    both, once, none = cohort, 0., 0.
    first = second = joint = single_stock = double_stock = 0.
    durations = np.zeros(217)
    for age in range(18):
        # Age bands give ~20/30/50 percent of first losses, with a small
        # separate hazard for a single event affecting both parents.
        a = both*.0025*(.6 if age<6 else .9 if age<12 else 1.5)*risk
        b = once*.0028*risk
        c = both*.000012*risk
        assert 0<=a+c<=both and 0<=b<=once
        first += a
        second += b
        joint += c
        both, once, none = both-a-c, once+a-b, none+b+c
        single_stock += once
        double_stock += none
        # Episodes, not unique identities. Cap each stay at the eighteenth
        # birthday using a mid-year birthday approximation.
        left = (18-age)*12-6
        for n, share, stays in [(a,.04,(3,6,9)), (a,.02,(24,48,72)),
                                (b+c,.40,(24,60,108))]:
            for months in stays:
                durations[min(months,left)] += n*min(1,share*family)/len(stays)
    assert abs(both+once+none-cohort)<1e-6
    # For a Poisson stream of d-month stays, the number already present
    # with r further months of care, r=1..d-1, has mean arrivals/12.
    # Generate the stock that predates January and all new monthly cohorts.
    rng = np.random.default_rng(84271+pop)
    change = np.zeros((YEARS,13),dtype=np.int32)
    for d in np.flatnonzero(durations):
        rate = durations[d]/12
        for remaining in range(1,min(12,d)):
            n = rng.poisson(rate,YEARS)
            change[:,0] += n
            change[:,remaining] -= n
        change[:,0] += rng.poisson(rate*max(0,d-12),YEARS)
        new = rng.poisson(rate,(YEARS,12))
        change[:,:12] += new
        if d<12:
            change[:,d:12] -= new[:,:12-d]
    occ = change[:,:12].cumsum(1)
    expected = np.dot(np.arange(len(durations)),durations)/12
    assert occ.min()>=0 and abs(occ.mean()-expected)<max(.27,expected*.025)
    peak = occ.max(1)
    q = lambda x:int(np.quantile(peak,x,method='higher'))
    # One spare group to receive siblings or temporarily close a house.
    units = max(5,ceil(q(.99)/CAP)+1)
    return dict(children=round(pop*.24),first=round(first,2),second=round(second,2),
                joint=round(joint,2),annualBoth=round(second+joint,2),
                either=round(first+second+joint,2),singleStock=round(single_stock),
                doubleStock=round(double_stock),ever=round(100*(once+none)/cohort,3),
                by18=round(100*none/cohort,4),episodes=round(durations.sum(),2),
                mean=round(expected,2),p50=q(.5),p95=q(.95),p99=q(.99),units=units,
                raw=ceil(q(.99)/CAP),oneShort=round(float((peak>(units-1)*CAP).mean()*100),2),
                overflow=[round(float((peak>i*CAP).mean()*100),2) for i in range(1,17)])

if __name__=='__main__':
    for pop in POPS:
        print(pop, children(pop))
