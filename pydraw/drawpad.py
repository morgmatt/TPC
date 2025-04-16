import matplotlib.style
import matplotlib as mpl
import matplotlib.pyplot as plt
import matplotlib.ticker as plticker
import matplotlib.lines as lines
import matplotlib.patches as patches
import matplotlib.text as text
import matplotlib.collections as collections
import matplotlib.mlab as mlab
import matplotlib.colors as mcolors
from mpl_toolkits.axes_grid1 import ImageGrid
from matplotlib.font_manager import FontProperties
import numpy as np
import sys
# pyRoot import #########################################
#sys.path.append("/usr/opt/root/lib/root")
#from ROOT import TCanvas, TFile, TProfile, TNtuple, TH1F, TH2F
#from ROOT import gROOT, gBenchmark, gRandom, gSystem, Double

#########################################################
# ANCILLARY FUNCTIONS
def q2x(q):
#  x = -1
#  if q > -1 & q < 1152:
   x = q % 36
   return x

def q2y(q):
#  x = -1
#  if q > -1 & q < 1152:
   x = q // 36
   return x

def xy2q(x,y):
   q = y*36 + x
#  if q > 1151 | q < 0:
#      q=-1
   return q

#########################################################
# INIT FUNCTION
# chiamata da C per inizializzazione - histogrammi etc ...
def drawpadinit(mypypin): 
   global init
#  global c1, hfile, hpx, hpxy, ntuple, histos, rannor, rndm
#  mypypin = ntuple
   init = 1
   print("Python Init Function with input ", mypypin[0]," with val ",init)

# Show rc file name
#  print(matplotlib.matplotlib_fname())

# Benckmark start
## gBenchmark.Start( 'DrawPad' )

# ROOT Initialize random number generator.
#  gRandom.SetSeed()
#  rannor, rndm = gRandom.Rannor, gRandom.Rndm

# ROOT Part --- histograms should be global to be accessed from other functions  
#  c1 = TCanvas( 'c1', 'DrawPad', 200, 10, 700, 500 )
#  c1.SetGrid()
#  fun1 = TF1( 'fun1', 'abs(sin(x)/x)', 0, 10 )
#  fun1.Draw()
#  raw_input("Press Enter to continue...")

# ROOT open files
#  hfile = gROOT.FindObject( 'py-hsimple.root' )
#  if hfile:
#     hfile.Close()
#  hfile = TFile( 'pyRoot.root', 'RECREATE', 'ROOT file with histograms' )

# ROOT Create histograms, ntuple
#  hpx    = TH1F( 'hpx', 'This is the px distribution', 100, -4, 4 )
#  hpxy   = TH2F( 'hpxy', 'py vs px', 40, -4, 4, 40, -4, 4 )
#  ntuple = TNtuple( 'ntuple', 'ntuple', 'px:py:pz:random:i' )

# ROOT For speed, bind and cache the Fill member functions,
#  histos = [ 'hpx', 'hpxy', 'ntuple' ]
#  for name in histos:
##    exec('global %sFill' % name)
#     exec('%sFill = %s.Fill' % (name,name))

# ROOT TCanvas is not refreshed in other functions -> close and reopen
#  c1.Close()

   return 1

#########################################################
# EXIT FUNCTION
# chiamata da C per chiudere - histogrammi etc...
def drawpadexit(mypypin):
   global init 
#  global c1, hfile, hpx, hpxy, ntuple, histos, rannor, rndm
## for name in histos:
##    exec('global %sFill' % name)

#  mypypin = ntuple
   print("Python Exit Function with input ", mypypin[0]," with prev val ",init)
   init = 3 # exit

# ROOT Destroy member functions cache.
#  for name in histos:
#     exec('del %sFill' % name)
#  del histos

# ROOT print(c1)
#  c1 = TCanvas( 'c1', 'DrawPad', 200, 10, 700, 500 )
#  c1.SetGrid()
#  c1.Modified()
#  c1.Update()
#  hpx.Draw()
#  raw_input("Press Enter to continue...")
#  c1.Close()

# ROOT write files
#  hfile = gROOT.FindObject( 'py-hsimple.root' )

# Benckmark end
## gBenchmark.Show( 'hsimple' )

   return 1

#########################################################
# LOOP FUNCTION
# chiamata da C per ogni evento
# global variables sono viste da altre funzioni,
# ...funzioni anche se chiamate in momenti diversi !!!
def drawpad(p,q,a,t,wf):
   global RetVal 
   global init
#  global c1, hfile, hpx, hpxy, ntuple, histos, rannor, rndm
## for name in histos:
##    exec('global %sFill' % name)

   RetVal = 1
   print("Python Loop Function with prev val ",init)
   init = 2

# ROOT Test
#  px, py = Double(), Double()
#  for i in range( 100 ):
#     # Generate random values
#     rannor( px, py )
#     pz = px*px + py*py
#     random = rndm(1)
   
#     hpx.Fill( px )
#     hpxy.Fill( px, py )
#     ntuple.Fill( px, py, pz, random, i )
   
## if gSystem.ProcessEvents():            # allow user interrupt
##    break
 
# ROOT Update display
#  c1 = TCanvas( 'c1', 'DrawPad', 200, 10, 700, 500 )
#  c1.SetGrid()
#  hpx.Draw()
#  c1.Modified()
#  c1.Update()
#  raw_input("Press Enter to continue...")
#  c1.Close()
   
   print (" -> Active pads ", p[0])
#  for i in range(0, p[0]):
#     print (q[i],a[i],t[i])

#  plt.scatter(x, y, c=colors, marker='s', s=sizes, alpha=0.3, cmap='viridis')

#  for i in range(0, p[0]):
#     print (q[i],t[i],a[i])

   if p[0] < 1:
      return p[0]

   def q2p(qq):
      ppq=-1
      for i in range (0,p[0]):
         if qq == q[i]:
            ppq = i
      return ppq

# ---------------------------------------------
# DRAWPAD - DEFAULT
# ---------------------------------------------

# ---------------------------------------------
# sottrazione del minimo in ampiezze -> TODO
# ---------------------------------------------
#  zwf=[]
#  zq=[]
#  zt=[]
#  for pp in range(0, p[0]):
#     nwf=np.array(wf[pp])
#     cwf=np.nonzero(nwf>0)[0] #core waveform #np.nonzero e` 
#     t0=np.take(cwf,0)
#     t1=np.take(cwf,-1)
#     deltat=len(cwf)
#     print(t0,t1,deltat)
#     wfmin=np.min(nwf[cwf])
#     zwf.append(np.where(nwf>0,nwf-wfmin,0))
#     zq.append(np.max(zwf[pp])
#     zt.append(np.argmax(zwf[pp])

# ---------------------------------------------
#  fig, axi = plt.subplots(2,2)
   fig=plt.figure()
#  fig.set_size_inches(6, 5)
   fig.set_size_inches(9, 8)

# ---------------------------------------------
   n1 = p[0]
   x1 = np.zeros(n1)
   y1 = np.zeros(n1)
   c1 = np.zeros(n1)
   s1 = np.zeros(n1)
   for i in range(0, n1):
      x1[i] = q[i] % 36
      y1[i] = q[i] // 36
      c1[i] = float(a[i]) / 4096

   plt.subplot(2,2,1)
   plt.scatter(x1, y1, c=c1, marker='s', cmap='jet', picker=1)
   plt.colorbar();  # show color scale
   plt.xlim(0,36)
   plt.ylim(0,32)

# ---------------------------------------------
   n2 = p[0]
   x2 = np.zeros(n2)
   y2 = np.zeros(n2)
   c2 = np.zeros(n2)
   s2 = np.zeros(n2)
   for i in range(0, n2):
#     x2[i] = q[i] % 36
#     y2[i] = q[i] // 36
      y2[i] = q[i] // 36
      x2[i] = t[i]
      c2[i] = a[i] / 100
 
   plt.subplot(2,2,2)
#  plt.scatter(x2, y2, c=c2, s=c2, alpha=0.3, cmap='seismic')
#  plt.xlim(0,36)
#  plt.ylim(0,32)

   plt.scatter(x2, y2, c=c2, marker='s', cmap='jet')
   plt.colorbar();  # show color scale
   plt.xlim(0,510)
   plt.ylim(0,32)
# ---------------------------------------------
   n3 = p[0]
   x3 = np.zeros(n2)
   y3 = np.zeros(n2)
   c3 = np.zeros(n2)
   s3 = np.zeros(n2)
   for i in range(0, n3):
      x3[i] = q[i] % 36
      y3[i] = t[i]
      c3[i] = a[i] / 100
 
   plt.subplot(2,2,3)
   plt.scatter(x3, y3, c=c3, marker='s', cmap='jet')
   plt.colorbar();  # show color scale
   plt.xlim(0,36)
   plt.ylim(0,510)

# ---------------------------------------------
   n4 = p[0]
   x4 = np.zeros(n4)
   y4 = np.zeros(n4)
   c4 = np.zeros(n4)
   s4 = np.zeros(n4)
   for i in range(0, n4):
      x4[i] = q[i] % 36
      y4[i] = q[i] // 36
      c4[i] = float(t[i]) / 510.0 
 
   plt.subplot(2,2,4)
   line1 = plt.scatter(x4, y4, c=c4, marker='s', cmap='jet')
   plt.colorbar();  # show color scale
   plt.xlim(0,36)
   plt.ylim(0,32)
# ---------------------------------------------
# FUNCTION SHOW WAVEFORMS 
# ---------------------------------------------
   def showwf():
      global move
      move =0

# analisi waveforms ---------------------------
      w0=np.zeros(p[0])
      xwf=np.array(range(len(wf[0])))
      print(len(wf[0]))
#     xwf=np.linspace(0,510,511)
      t0=[] # time first sample above ped thr
      t1=[] # time last sample above ped thr
      deltat=[]
      #
      zwf=[]   # wf zs
      zqmax=[] # wf ampl max
      ztmax=[] # time when wf reach max
      zqmin=[] # wf ampl min
      ztmin=[] # time when wf reach min
      #
      dwf=[]   # derivative wf
      dtmax=[] # time when derivative reach max
      dtmin=[] # time when derivative reach min
      dqmax=[] # max derivative
      dqmin=[] # min derivative
      #
      iwf=[]   # integral wf (cumulative sum)
      #
      kwf=[]   # cumulative wf (sort samples)
      ktmax=[] # time when cumulative reach max (first time, ref to 510, max val)
      kqmax=[] # saturation value
      #
      zsat=[]  # number of samples in saturation
      #
      zfc=[]   # fit coefficients
      zfx=[]   # fit x vector (no sat values)
      zfy=[]   # fit y vector (no sat values)
      ftmax=[] # time when fit is max (correction for saturation)
      fqmax=[] # ampl fit at max (correctoin for saturation)
      #
      z1wf=[]   # wf zs - sat correction
      z1qmax=[] # wf ampl max - sat corr.
      z1tmax=[] # time when wf reach max - sat corr.
      z1qmin=[] # wf ampl min - sat corr.
      z1tmin=[] # time when wf reach min - sat corr.
      #
      d1wf=[]   # derivative wf - sat corr.
      d1tmax=[] # time when derivative reach max - sat corr.
      d1tmin=[] # time when derivative reach min - sat corr.
      d1qmax=[] # max derivative - sat corr.
      d1qmin=[] # min derivative - sat corr.
      d1width=[] # derivative t max-mix
      d1slopes=[] # derivative max-mix
      #
      i1wf=[]   # integral wf (cumulative sum) - sat corr.
      #
      k1wf=[]   # cumulative wf (sort samples) - satc corr.
      k1tmax=[] # time when cumulative reach max (first time, ref to 510, max val)
      k1qmax=[] # saturation value
      z1sat=[]
      for pp in range(0, p[0]):
         nwf=np.array(wf[pp])
         sortnwf=np.sort(nwf) # cumulativa
         isortwf=np.argsort(nwf)
         cwf=np.nonzero(nwf>0)[0] #core waveform indexes #np.nonzero e` 
         for ii in range(0,10): print(cwf[ii])
         t0.append(np.take(cwf,0))
         t1.append(np.take(cwf,-1))
         deltat.append(len(cwf))
#        print(t0[pp],t1[pp],deltat)
         wfmin=np.min(nwf[cwf])
#        zwf.append(np.where(nwf>0,nwf-wfmin,0)) # sottrai minimo
         swf=np.where(nwf>0,nwf-wfmin,0)
         zwf.append(np.where(nwf>0,nwf-nwf[cwf[0]],0)) # sottrai primo punto
         dwf.append(np.gradient(zwf[pp]))
         iwf.append(np.cumsum(zwf[pp]))
         szwf=np.sort(zwf[pp]) # cumulativa
#        kwf.append(np.roll(szwf,-t1[pp]))
         kwf.append(szwf)
         zqmax.append(np.max(zwf[pp]))
         ztmax.append(np.argmax(zwf[pp]))
         zqmin.append(np.min(zwf[pp]))
         ztmin.append(np.argmin(zwf[pp]))
         dqmax.append(np.max(dwf[pp]))
         dtmax.append(np.argmax(dwf[pp]))
         dqmin.append(np.min(dwf[pp]))
         dtmin.append(np.argmin(dwf[pp]))
         kqmax.append(np.max(kwf[pp]))
         ktmax.append(np.argmax(kwf[pp]))
         zsat.append(509-ktmax[pp])
# fit for max (in case of saturation) ---------
         ndeg=3
         dtfit=0
#        print("fit padno ",pp)
         if dtmin[pp]-dtmax[pp] > 5:
            rr=range(dtmax[pp]-dtfit,dtmin[pp]+1+dtfit)
#           print("range",rr)
            xx=np.take(xwf,rr)
            yy=np.take(zwf[pp],rr)
            if zsat[pp] > 0:
#              print ("samples saturate ------> ",zsat[pp],kqmax[pp])
#              print ("x,y list ",xx,yy)
               kq=kqmax[pp]
               xf=xx[(yy<kq)]
               yf=yy[(yy<kq)]
#              print ("satura x,y ",xxx,yyy)
#              print ("len x,y,xx,yy ",len(xx),len(yy),len(xxx), len(yyy))
#              print ("x,y list ",xx,yy)
            else:
               xf=xx
               yf=yy
            cc=np.polyfit(xf, yf, ndeg)
         else:
            xx=np.array([0])
            yy=np.array([0])
            cc=(np.zeros(ndeg+1))
#        print (xx,yy,cc)
         zfx.append(xx)
         zfy.append(yy)
         zfc.append(cc)
         fxx=zfx[pp]
         ffit=np.poly1d(zfc[pp])
         fyy=ffit(fxx)
         fqmax.append(np.max(fyy))
         ftmax.append(fxx[np.argmax(fyy)])
         zfwf=np.array(zwf[pp])
         if zsat[pp] > 0:
           zfwf[fxx]=fyy
         z1wf.append(zfwf)
# ---------------------------------------------
         d1wf.append(np.gradient(z1wf[pp]))
         i1wf.append(np.cumsum(z1wf[pp]))
         sz1wf=np.sort(z1wf[pp]) # cumulativa
#        kwf.append(np.roll(szwf,-t1[pp]))
         k1wf.append(sz1wf)
         z1qmax.append(np.max(z1wf[pp]))
         z1tmax.append(np.argmax(z1wf[pp]))
         z1qmin.append(np.min(z1wf[pp]))
         z1tmin.append(np.argmin(z1wf[pp]))
         d1qmax.append(np.max(d1wf[pp]))
         d1tmax.append(np.argmax(d1wf[pp]))
         d1qmin.append(np.min(d1wf[pp]))
         d1tmin.append(np.argmin(d1wf[pp]))
         d1width.append(d1tmin[pp]-d1tmax[pp])
         d1slopes.append(d1qmax[pp]-d1qmin[pp])
         k1qmax.append(np.max(k1wf[pp]))
         k1tmax.append(np.argmax(k1wf[pp]))
         z1sat.append(509-k1tmax[pp])
# ---------------------------------------------
# analisi tracks ------------------------------
      trkmint=np.min(ztmax)
      trkmaxt=np.max(ztmax)
# ---------------------------------------------

# on key move or exit -------------------------
      def showwf_on_key(event):
         global move
         print('(showwf) you pressed key', event.key, event.xdata, event.ydata)
         if event.key == "q": # chiude comunque la finestra
            move=0
         elif event.key == "n":
            move=0
            plt.close(event.canvas.figure)  
         elif event.key == "escape": # exit showwf
            move=-1
            plt.close(event.canvas.figure) 
         elif event.key == "right":
            move=1
         elif event.key == "left":
            move=2
         elif event.key == "up":
            move=3
         elif event.key == "down":
            move=4
         elif event.key == "h":
            move=10
         return True
# ---------------------------------------------
      
# show waveforms and plots --------------------
# setup fonts
      font = FontProperties()
      font.set_family('serif')
      font.set_name('Times New Roman')
      font.set_style('italic')
#     ax2.set_xlabel('time [s]', fontsize='large', fontweight='bold')
#     ax2.set_ylabel('Damped oscillation [V]', fontproperties=font)
#     for tick in ax2.get_xticklabels(): tick.set_fontname("Dejavu Serif") tick.set_fontstyle("italic")
#     for tick in ax2.get_yticklabels(): tick.set_fontname("Dejavu Serif")

# main waveform figure 
#     fig2, (ax1,ax2,ax3,ax4) = plt.subplots(2,2)
      gridsize = (4, 5)
      fig2 = plt.figure()
      fig2.set_size_inches(11, 8)
      ax2 = plt.subplot2grid(gridsize, (0, 1), colspan=2, rowspan=1) # full wf
      ax1 = plt.subplot2grid(gridsize, (2, 1), colspan=2, rowspan=2) # projection
      ax3 = plt.subplot2grid(gridsize, (0, 0)) # zoom wf
      ax4 = plt.subplot2grid(gridsize, (1, 0)) # derivative 
      ax5 = plt.subplot2grid(gridsize, (2, 0)) # cumulative
      ax6 = plt.subplot2grid(gridsize, (3, 0)) # sorted
      ax7 = plt.subplot2grid(gridsize, (1, 1), colspan=2, rowspan=1) # histo
      ax8 = plt.subplot2grid(gridsize, (0, 3), colspan=2, rowspan=1) # histo
      ax9 = plt.subplot2grid(gridsize, (1, 3), colspan=2, rowspan=1) # histo
      ax10= plt.subplot2grid(gridsize, (2, 3), colspan=2, rowspan=1) # histo
      ax11= plt.subplot2grid(gridsize, (3, 3)) # scatter
      ax12= plt.subplot2grid(gridsize, (3, 4)) # scatter
      axl=[ax1,ax2,ax3,ax4,ax5,ax6,ax7,ax8,ax9,ax10,ax11,ax12]
# ax's setup
      for i in range(0,12):
         aax=axl[i]
         aax.set(xlim=(0, 510), ylim=(-20, 4120))
#        aax.xaxis.set_major_locator(plticker.IndexLocator(base=50,offset=0))
#        aax.xaxis.set_minor_locator(plticker.IndexLocator(base=10,offset=0))
#        aax.yaxis.set_major_locator(plticker.IndexLocator(base=200,offset=0))
#        aax.yaxis.set_minor_locator(plticker.IndexLocator(base=100,offset=0))
         aax.xaxis.set_major_locator(plticker.AutoLocator())
         aax.xaxis.set_minor_locator(plticker.AutoLocator())
         aax.yaxis.set_major_locator(plticker.AutoLocator())
         aax.yaxis.set_minor_locator(plticker.AutoLocator())
         aax.grid(True) # default modificato in rc file 
         aax.spines['right'].set_color('none')
         aax.spines['top'].set_color('none')
#        plt.xticks(fontproperties=font) # funziona ma solo sull ultimo
#        plt.yticks(fontproperties=font)
#        aax.set_xticklabels(fontproperties=font)
#        aax.set_yticklabels(fontproperties=font)
# ax specific setting
#     ax2.grid(True, linewidth=0.3,linestile=':',color="black")
      ax1.xaxis.set_major_locator(plticker.IndexLocator(base=4,offset=-0.5))
      ax1.xaxis.set_minor_locator(plticker.IndexLocator(base=1,offset=-0.5))
      ax1.yaxis.set_major_locator(plticker.IndexLocator(base=4,offset=-0.5))
      ax1.yaxis.set_minor_locator(plticker.IndexLocator(base=1,offset=-0.5))
      ax1.grid(True, which="both") # default modificato in rc file 
      ax10.grid(True, which="both") # default modificato in rc file 
      ax11.grid(True, which="both") # default modificato in rc file 
      ax12.grid(True, which="both") # default modificato in rc file 
# contenuti di ax's
# curve
#     xwf=range(len(wf[0]))
      line20, = ax2.plot(xwf,wf[0],linewidth=0.8,color="blue")
#     line21, = ax2.plot(xwf,wf[0],linewidth=0.8,color="blue")
#     line22, = ax2.plot(xwf,wf[0],linewidth=0.8,color="orange")
      line30, = ax3.plot(xwf,wf[0],linewidth=0.8,color="grey")
      line31, = ax3.plot(xwf,wf[0],linewidth=0.8,color="brown")
      line40, = ax4.plot(xwf,wf[0],linewidth=0.8,color="grey")
      line41, = ax4.plot(xwf,wf[0],linewidth=0.8,color="brown")
      line50, = ax5.plot(xwf,wf[0],linewidth=0.8,color="grey")
      line51, = ax5.plot(xwf,wf[0],linewidth=0.8,color="brown")
      line60, = ax6.plot(xwf,wf[0],linewidth=0.8,color="grey")
      line61, = ax6.plot(xwf,wf[0],linewidth=0.8,color="brown")
      line70, = ax7.plot(xwf,wf[0],linewidth=0.8,color="grey")
      line71, = ax7.plot(xwf,wf[0],linewidth=0.8,color="blue")
# linee, punti, etc...
      x_values = [0]
      y_values = [0]
      line6, = ax1.plot(x_values, y_values, marker="x", markersize=10, color='brown')
# -----------
      line0 = lines.Line2D([0,0],[0,0], lw=0.6, color='black', axes=ax2)
      ax2.add_line(line0)
      line1 = lines.Line2D([0,0],[0,0], lw=0.6, color='black', axes=ax2)
      ax2.add_line(line1)
      line3 = lines.Line2D([0,0],[0,0], lw=0.6, color='green', axes=ax2)
      ax2.add_line(line3)
      line4 = lines.Line2D([0,0],[0,0], lw=0.6, color='green', axes=ax2)
      ax2.add_line(line4)
      line7 = lines.Line2D([0,0],[0,0], lw=1.5, color='orange', axes=ax2)
      ax2.add_line(line7)
      line8 = lines.Line2D([0,0],[0,0], lw=1.5, color='orange', axes=ax2)
      ax2.add_line(line8)
      x_values = [0]
      y_values = [0]
      line5, = ax2.plot(x_values, y_values, marker=".", markersize=5, color='brown')
# -----------
      line300 = lines.Line2D([0,0],[0,0], lw=0.6, color='green', axes=ax3)
      ax3.add_line(line300)
      line301 = lines.Line2D([0,0],[0,0], lw=0.6, color='green', axes=ax3)
      ax3.add_line(line301)
      line302 = lines.Line2D([0,0],[0,0], lw=0.6, color='black', axes=ax3)
      ax3.add_line(line302)
# -----------
# -----------
# -----------
# -----------
      line700 = lines.Line2D([0,0],[0,0], lw=0.3, color='green', axes=ax7)
      ax7.add_line(line700)
      line701 = lines.Line2D([0,0],[0,0], lw=0.3, color='green', axes=ax7)
      ax7.add_line(line701)
      line702 = lines.Line2D([0,0],[0,0], lw=1.0, color='blue', axes=ax7)
      ax7.add_line(line702)
# -----------
# -----------
      line900 = lines.Line2D([0,0],[0,0], lw=0.8, color='black', axes=ax9)
      ax9.add_line(line900)
# -----------
      line1000 = lines.Line2D([0,0],[0,0], lw=0.8, color='black', axes=ax10)
      ax10.add_line(line1000)
# -----------
# -----------
# -----------
# scatter 
      n1 = p[0]
      x1 = np.zeros(n1)
      y1 = np.zeros(n1)
      c1 = np.zeros(n1)
      s1 = np.zeros(n1)
      for i in range(0, n1):
         x1[i] = q[i] % 36
         y1[i] = q[i] // 36
#        c1[i] = float(a[i]) / 4096
         c1[i] = float(zqmax[i]) / 4096
      ax1.set(xlim=(0, 36), ylim=(0, 32))
#     line10 = ax1.scatter(x1, y1, c=c1, marker='s', cmap='jet', picker=1)
      line10 = ax1.scatter(x1, y1, c=c1, marker='s', cmap='bwr', picker=1)
#     fig.colorbar(line10, fraction=0.1, ax=ax1)
# inset
#     ax2in   = ax2.inset_axes([0.1, 0.2, 0.3, 0.3])
#     line30, = ax2in.plot(xwf,wf[0],linewidth=0.8,color="brown")
# -----------
#     ax11.set(xlim=(0, 510), ylim=(0, 5000))
#     line110 = ax11.scatter(ftmax, fqmax, marker='c', cmap='bwr', picker=1)
# histograms 
#     [n80,X80,V80]=ax8.hist(ftmax, 100, histtype='step', stacked=True, fill=False)
#     [n90,X90,V90]=ax9.hist(fqmax, 100, histtype='step', stacked=True, fill=False)
#     [n100,X100,V100]=ax10.hist(d1width, 100, histtype='step', stacked=True, fill=False)
      [h110,x110,y110,img110]=ax11.hist2d(ftmax, fqmax, bins=(100,100), norm=mcolors.LogNorm(), cmap=plt.cm.jet)
#     [h120,x120,y120,img120]=ax12.hist2d(d1width, d1slopes, bins=(100,100), norm=mcolors.LogNorm(), cmap=plt.cm.jet)
# plot loop -----------------------------------
      px = 0
      py = 0
      pp = 0
      done = 0
      while not done:
#     for pp in range(0, p[0]):
         if move == 1:
            px += 1     
         elif move == 2:
            px -= 1     
         elif move == 3:
            py += 1     
         elif move == 4:
            py -= 1     
#        elif move == 10:
#           print ("in loop - move 10 - pp=",pp)
         px = px % 36
         py = py % 32
         pad = xy2q(px,py) 
         pp = q2p(pad)
         print ("in loop - px,py,pad,pp=",px,py,pad,pp)
#        px = q2x(q[pp])
#        py = q2y(q[pp])
# plot amplitudes -----------------------------
# ax6 ---
         ax1.set(xlim=(px-10, px+10), ylim=(py-10, py+10))
         line6.set_xdata(px)
         line6.set_ydata(py)
# ------------------------------------------
         if pp > -1:
# plot waveforms ------------------------------
# ------------------------------------------
# ax2 ---
#           ax2.set(xlim=(0, 510), ylim=(-20, 4120))
            ax2.set(xlim=(np.min(t0),np.max(t1)), ylim=(-20, 4120))
            line20.set_ydata(zwf[pp])
            line0.set_data([t0[pp],t0[pp]],[0,zqmax[pp]])
            line1.set_data([t1[pp],t1[pp]],[0,zqmax[pp]])
            line3.set_data([ztmax[pp],ztmax[pp]],[0,zqmax[pp]])
            line4.set_data([ztmax[pp]-10,ztmax[pp]+10],[zqmax[pp],zqmax[pp]])
            line5.set_xdata(ztmax[pp])
            line5.set_ydata(zqmax[pp])
            line7.set_data([trkmint,trkmint],[0,4000])
            line8.set_data([trkmaxt,trkmaxt],[0,4000])
# ------------------------------------------
# ax3 ---
#           ax3.set(xlim=(t0[pp]-20, t1[pp]+20), ylim=(-100, zqmax[pp]+200))
            ax3.set(xlim=(t0[pp]-20, t1[pp]+20), ylim=(0, max(zqmax[pp],fqmax[pp])*1.5))
            line30.set_ydata(zwf[pp])
            line31.set_ydata(z1wf[pp])
            line300.set_data([dtmax[pp],dtmax[pp]],[0,zqmax[pp]*1.2])
            line301.set_data([dtmin[pp],dtmin[pp]],[0,zqmax[pp]*1.2])
            line302.set_data([dtmin[pp],dtmin[pp]],[0,zqmax[pp]*1.2])
# ---------------------------------------------
# ax4 ---
#           ax4.set(xlim=(t0[pp]-20, t1[pp]+20), ylim=(-20+np.min(dwf[pp]), np.max(dwf[pp])+20))
            ax4.set(xlim=(t0[pp]-20, t1[pp]+20), ylim=(-20+np.min(d1wf[pp]), np.max(d1wf[pp])+20))
            line40.set_ydata(dwf[pp])
            line41.set_ydata(d1wf[pp])
# ---------------------------------------------
# ax5 ---
#           ax5.set(xlim=(t0[pp]-20, t1[pp]+20), ylim=(-20, np.max(iwf[pp])*1.2))
            ax5.set(xlim=(t0[pp]-20, t1[pp]+20), ylim=(-20, np.max(i1wf[pp])*1.2))
            line50.set_ydata(iwf[pp])
            line51.set_ydata(i1wf[pp])
# ---------------------------------------------
# ax6 ---
#           ax6.set(xlim=(t0[pp]-20, t1[pp]+20), ylim=(-20, zqmax[pp]+200))
#           ax6.set(xlim=(510-deltat[pp]-20, 510+20), ylim=(-20, zqmax[pp]+200))
            ax6.set(xlim=(510-deltat[pp]-20, 510+20), ylim=(-20, z1qmax[pp]+200))
            line60.set_ydata(kwf[pp])
            line61.set_ydata(k1wf[pp])
# ---------------------------------------------
# ax7 ---
            ax7.set(xlim=(t0[pp], t1[pp]), ylim=(0, max(zqmax[pp],fqmax[pp])*1.5))
            line70.set_ydata(zwf[pp])
            fxx=zfx[pp]
            line71.set_xdata(fxx)
            ffit=np.poly1d(zfc[pp])
            fyy=ffit(fxx)
            line71.set_ydata(fyy)
            line700.set_data([dtmax[pp],dtmax[pp]],[0,zqmax[pp]*1.2])
            line701.set_data([dtmin[pp],dtmin[pp]],[0,zqmax[pp]*1.2])
            line702.set_data([ftmax[pp],ftmax[pp]],[0,fqmax[pp]*1.2])
# ---------------------------------------------
# ax8 ---
#           ax8.cla()
#           colors = ['tan', 'lime']
            colors = ['tan']
            if move == 10:
               [n80,X80,V80]=ax8.hist(ftmax, 100, histtype='step', stacked=True, fill=False, color=colors, cumulative=True)
            else:
               [n80,X80,V80]=ax8.hist(ftmax, 100, histtype='step', stacked=True, fill=False, color=colors)
            ax8.set(xlim=(0, 510), ylim=(0, max(n80)*1.1))
# ax9 ---
#           ax9.cla()
            colors = ['tan']
            hvar = d1slopes
#           [n90,X90,V90]=ax9.hist(fqmax, 100, histtype='step', stacked=True, fill=False, color=colors)
#           ax9.set(xlim=(0, max(fqmax)*1.1), ylim=(0, max(n90)*1.1))
            [n90,X90,V90]=ax9.hist(hvar, 100, histtype='step', stacked=True, fill=False, color=colors)
            ax9.set(xlim=(0, max(hvar)*1.1), ylim=(0, max(n90)*1.1))
            line900.set_data([hvar[pp],hvar[pp]],[0,max(n90)])
# ax10 ---
#           ax10.cla()
            colors = ['tan']
            [n100,X100,V100]=ax10.hist(d1width, 100, histtype='step', stacked=True, fill=False, color=colors)
            ax10.set(xlim=(0, max(d1width)*1.1), ylim=(0, max(n100)*1.1))
            line1000.set_data([d1width[pp],d1width[pp]],[0,max(n100)])
# ax12 ---
#           ax12.cla()
            [h120,x120,y120,img120]=ax12.hist2d(d1width, d1slopes, bins=(100,100), norm=mcolors.LogNorm(), cmap=plt.cm.jet)
            ax12.set(xlim=(0, max(d1width)*1.1), ylim=(0, max(d1slopes)*1.1))
# ---------------------------------------------
            print("in loop: t=",t[pp],"ztmax=",ztmax[pp],"zqmax=",zqmax[pp],"zsat=",zsat[pp])
         else:
            print("pad (",px,py,") has no signal")
#           line20.set_ydata(w0)
#           line30.set_ydata(w0)
#           line40.set_ydata(w0)
#           line50.set_ydata(w0)
#           line60.set_ydata(w0)
# ---------------------------------------------
         fig2.canvas.draw()
         fig2.canvas.flush_events()
# ---------------------------------------------
# alternative to keyboard push
         idwfshow = fig2.canvas.mpl_connect('key_press_event', showwf_on_key)
# keyboard push
         plt.waitforbuttonpress()
         if move<0: break
#        plt.show(fig2) # non usi perche` blocca
#        plt.draw() # puoi usare in alternativa a canvas.draw
# --- end loop sulle pad con segnale ------------------------
      plt.close(fig2) 

      return True
# ---------------------------------------------
   def ondclick(event):
#     print('%s click: button=%d, x=%d, y=%d, xdata=%f, ydata=%f' %
#         ('double' if event.dblclick else 'single', event.button,
#         event.x, event.y, event.xdata, event.ydata))
      if event.dblclick:
#        plt.close(fig1) # se usi questo allora onclick2 deve essere nested 
         plt.close(event.canvas.figure) # questo evita uso di nested ... potrebbe esserci solo una onclick ...
      return True

   def onclick(event):
#     if plt.fignum_exists(fig1.number):
#        plt.close(fgi1.number)

      mevent=event.mouseevent
      index = event.ind
      ind = index[0]

#     fig= plt.gcf() # in nested fuction, conosci gia la figura 
#     print('pick : ind=%d, x(ind)=%f, y(ind)=%f,' % (ind,x1[ind],y1[ind]))
      print(index)
      px = q2x(q[ind])
      py = q2y(q[ind])

      fig1, ax1 = plt.subplots(5,5)
      fig1.set_size_inches(8, 8)

      for i in range(0, 5):
         for j in range(0, 5):
            ppx=px+i-2
            ppy=py+j-2
            pad = xy2q(ppx,ppy) 
#           if pad > -1:
            pp = q2p(pad)
            print ("warning picking too many",pad,ppx,ppy,pp)
            jj=2-j
            ii=i
            if pp > -1:
               ax1[jj][ii].xaxis.set_major_locator(plticker.MultipleLocator(base=100))
               ax1[jj][ii].xaxis.set_minor_locator(plticker.MultipleLocator(base=100))
               ax1[jj][ii].plot(wf[pp],linewidth=2,color="black")
               ax1[jj][ii].grid(True, linewidth=1,color="cyan")

      eid = fig1.canvas.mpl_connect('button_press_event', ondclick)
      fig1.show()
# !! must use fig1.show() here ... otherwise when after closing fig1 with doubleclick doesnot open even fig anymore !!! 
#     plt.show(fig1)

      return True

   def on_key(event):
      print('(main) you pressed key', event.key, event.xdata, event.ydata)
      global RetVal
      if event.key == "q": # CLOSE (ANYWAY) THE CANVAS
         RetVal=1
         #plt.close(event.canvas.figure) # non serve per "q"
         #plt.close(fig) # qui va bene anche questo
      elif event.key == "n": # NEXT EVENT
         RetVal=1
         plt.close(event.canvas.figure)  
      elif event.key == "escape": # EXIT PROGRAM
         RetVal=0
         plt.close(event.canvas.figure) 
      elif event.key == "s": # SAVE CANVAS
         RetVal=1
         plt.close(event.canvas.figure) 
      elif event.key == "w": # WAVEFORM PLOTS
         showwf()
#     print('return value',RetVal)
      return True

   eid = fig.canvas.mpl_connect('key_press_event', on_key)
   cid = fig.canvas.mpl_connect('pick_event', onclick)
   did = fig.canvas.mpl_connect('button_press_event', ondclick)

   plt.show()

# ---------------------------------------------
#  RETURN
# ---------------------------------------------
#  print('return value',RetVal)
   if RetVal == 0:
      ReturnVal = 0
   else:
      ReturnVal = 1

   return ReturnVal

