"""Summarize all accepted timing runs, and model arithmetic (not RTL timings)."""
import csv, statistics, collections, math, pathlib
root=pathlib.Path(__file__).resolve().parent
out=root/'results'
groups=collections.defaultdict(list)
for r in csv.DictReader(open(out/'software.csv')):
    groups[r['revision'],r['build'],r['set']].append(r)
with open(out/'software_summary.csv','w') as f:
    w=csv.writer(f); w.writerow(['revision','backend','set','n','m','o','k','pk_bytes','sk_bytes','sig_bytes','repeats','samples','min_us','median_of_medians_us','median_repeat_p95_us','max_us','mean_us','reciprocal_mean_keys_per_s'])
    for (rev,mode,s),rows in sorted(groups.items()):
        if len(rows)!=3 or any(r['interop']!='PASS' for r in rows):continue
        vals=lambda k:[float(r[k]) for r in rows]
        mean=statistics.mean(vals('mean_ns'))
        w.writerow([rev,mode,s,*[rows[0][k] for k in ['n','m','o','k','pk_bytes','sk_bytes','sig_bytes']],len(rows),sum(map(int,vals('samples'))),round(min(vals('min_ns'))/1000,3),round(statistics.median(vals('median_ns'))/1000,3),round(statistics.median(vals('p95_ns'))/1000,3),round(max(vals('max_ns'))/1000,3),round(mean/1000,3),round(1e9/mean,2)])
# Dimensions and official byte counts parsed from exact pinned headers.
import re
with open(out/'workload.csv','w') as f:
    w=csv.writer(f); w.writerow(['revision','set','n','m','o','v','k','P1_vectors','P2_vectors','P3_vectors','AES_bytes','AES_128bit_blocks_ceil','SHAKE_output_bytes','P1O_scalar_MACs','OtT_scalar_MACs','P2_additions','upper_offdiag_additions','pk_bytes','sk_bytes','serialized_key_bytes'])
    for rev in ['r1','r2','r3']:
        h=(root/'sources'/rev/'include'/('mayo_constants.h' if rev=='r3' else 'mayo.h')).read_text()
        for i in [1,2,3,5]:
            p=lambda x:int(re.search(r'#define MAYO_'+str(i)+'_'+x+r'\s+(\d+)\b',h).group(1))
            n,m,o,k=(p(x) for x in ['n','m','o','k']);v=n-o
            p1=v*(v+1)//2;p2=v*o;p3=o*(o+1)//2
            aes=p('P1_bytes')+p('P2_bytes')
            w.writerow([rev,i,n,m,o,v,k,p1,p2,p3,aes,math.ceil(aes/16),p('pk_seed_bytes')+p('O_bytes'),p1*o*m,v*o*o*m,p2*m,o*(o-1)//2*m,p('cpk_bytes'),p('csk_bytes'),p('cpk_bytes')+p('csk_bytes')])
