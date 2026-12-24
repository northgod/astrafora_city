"""Offline invariants for the committed parcel registry. No build or web server."""
import json
import unittest
from collections import Counter
from pathlib import Path

import plan

D=plan.read_js('tools/quarters/plan.js')
R=D['rows']
B=D['blocks']

class TestQuarters(unittest.TestCase):
    def test_renderer_input(self):
        self.assertEqual(plan.header(D),(plan.CITY/'source/quarter_plan.hpp').read_text(encoding='utf8'))
        self.assertEqual(len(R),len(D['xy']))
        self.assertTrue(all(r[6] in (-1,1) and r[5] in (1,2) for r in R if r))

    def test_exclusions(self):
        welfare=plan.read_js('tools/welfare/survey.js')
        case=next(x for x in welfare['cases'] if x['pop']==203000)
        for places in case['sites']:
            for site in places:
                i=site['plot']
                if i>=0:self.assertEqual((R[i][1],R[i][2],R[i][8]),(2,0,2))
        for i in D['fixed']:
            row=R[int(i)-1]
            self.assertTrue(row[8] and not row[2])
        self.assertEqual(sum(1 for r in R if r and r[8]==1),22)

    def test_allocation(self):
        self.assertEqual(len({b[0] for b in B}),len(B))
        groups=[[] for _ in B]
        for r in R:
            if r:
                groups[r[0]].append(r)
                self.assertEqual(bool(r[2]),r[8]==0 and r[1]==0)
        for b,rows in zip(B,groups):
            uses=Counter(r[1] for r in rows)
            self.assertEqual([uses[j] for j in range(3)],b[2][1])
            low,mid,high=b[2]
            self.assertLessEqual(low[1],mid[1])
            self.assertLessEqual(mid[1],high[1])
            for a in b[2]:
                self.assertEqual(a[2],mid[2])
                self.assertEqual(sum(a),len(rows))
            self.assertEqual(b[4],sum(r[5] for r in rows if r[2]))
            if b[5]:self.assertTrue(b[3][0])
        for j,n in enumerate(D['people']):
            self.assertEqual(sum(b[5] for b in B if b[1]==j),n)
        self.assertEqual(sum(D['students'])+sum(D['people']),203000)

    def test_links(self):
        for i,r in enumerate(R):
            if not r or not r[4]:continue
            j=r[4]-1
            self.assertEqual((R[j][0],R[j][4]),(r[0],i+1))
            self.assertIn(frozenset([r[3],R[j][3]]),[{0,2},{1,4},{3,5}])
            self.assertLessEqual(plan.math.dist(D['xy'][i][:2],D['xy'][j][:2]),36.02)

    def test_ecology(self):
        text=(plan.CITY/'ecology/buildings.html').read_text(encoding='utf8')
        catalog=json.loads(text.split('<script id="town" type="application/json">')[1].split('</script>')[0])
        index={row[0]:row for row in catalog['rows']}
        for i,r in enumerate(R):
            if not r or not r[2]:continue
            entry=index[f'P{i+1:04}']
            self.assertEqual(entry[5],'quarters')
            self.assertIn(B[r[0]][0],entry[1])
            self.assertTrue(entry[10])
            self.assertEqual('quarterBox' in entry[10],r[3]==2)
            for choice in entry[10]:
                self.assertIn(catalog['rules'][choice][0],catalog['names'])

if __name__=='__main__':
    unittest.main()
