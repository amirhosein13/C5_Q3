import random,sys
seed=int(sys.argv[1]);random.seed(seed)
n=random.randint(2,int(sys.argv[2]));
mode=random.randint(0,4)
E=[]
if mode==0:
    m=random.randint(0,3*n)
    E=[(random.randrange(n),random.randrange(n)) for _ in range(m)]
elif mode==1: # dominance-ish
    for v in range(1,n):
        k=random.randint(1,3)
        for _ in range(k):E.append((random.randrange(v),v))
    for _ in range(random.randint(0,n)):
        a,b=random.randrange(n),random.randrange(n);E.append((a,b))
elif mode==2: # sparse with loops
    for _ in range(random.randint(0,2*n)):
        a=random.randrange(n);b=a if random.random()<.2 else random.randrange(n);E.append((a,b))
elif mode==3:
    for _ in range(random.randint(0,n+2)):
        a,b=random.randrange(n),random.randrange(n)
        E.append((a,b))
        if random.random()<.4:E.append((a,b))
else:
    p=list(range(n));random.shuffle(p)
    for i in range(1,n):
        E.append((p[random.randrange(i)],p[i]))
    for _ in range(random.randint(1,4)):E.append((p[random.randrange(n)],p[random.randrange(n)]))
print(n,len(E))
for a,b in E:print(a,b)
