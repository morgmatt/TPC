import matplotlib.pyplot as plt
import numpy as np
from drawpad import drawpad,drawpadinit,drawpadexit

p = np.random.randint(0,100,size=1)
drawpadinit(p,)
while 1:
   p = np.random.randint(0,100,size=1)
   q = np.random.randint(0,1151,size=1152)
   a = np.random.randint(0,1000,size=1152)
   t = np.random.randint(0,1000,size=1152)
   wf = []
   for pp in range(p[0]): 
      wf.append(np.random.randint(0,1000,size=510))

   ret = drawpad(p,q,a,t,wf)
   if ret == 0:
      break

drawpadexit(p,)
