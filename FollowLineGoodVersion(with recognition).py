from picamera.array import PiRGBArray
from picamera import PiCamera
import time
import cv2
import numpy as np
import serial
import requests
#from scanner import *
import skimage.io as iioo
from PIL import Image
from io import BytesIO
import random

#from __future__ import print_function

from time import gmtime, strftime, sleep
from bluepy.btle import Scanner, DefaultDelegate, BTLEException
import sys



SERIAL_PORT = '/dev/ttyACM0'
SERIAL_BAUDRATE = 115200
url = 'http://10.10.60.38/index.json'
urlJpg = "http://10.10.60.38/image-with-detection.jpg"

camera = PiCamera()
camera.resolution = (640, 360)
camera.rotation = 180
rawCapture = PiRGBArray(camera, size=(640, 360))
time.sleep(0.1)
p= 1
contR = 0
contImg = 0
x_last = 320
y_last = 180
foto =random.randint(1,10000)




def writeSerial(data,sp):
        
        sp.write(data)
        
def readSerial(sp):
        return sp.readline().replace("\n", "")

def InviaComando(angolo,errore):
        #sp = serial.Serial(SERIAL_PORT, SERIAL_BAUDRATE, timeout=1) 
        #print("ciao")
       
            # look for incoming tornado request
        comando = angolo+""+errore
        #time.sleep(0.5) 
        print(comando)
        global p
        
        data = comando
        
        #print (data)
        # send it to the serial device
        if((p%10) == 0):
            #writeSerial(data.encode(),sp)
            global contR
            if((contR%6)==0):
                
                
                r = requests.get(url)
                j= r.json()
                
                for l in j : 
                    
               
                    if(l['name_object'] == "persona"):
                        print("per")
                        data="per"
                        time.sleep(1)
                        

                        
                        #imahe = skimage.io.imread(BytesIO(requests.get(url).content))
                        
                       # r = requests.get(urlJpg)
                        #img = cv2.cvtColor(r, cv2.COLOR_BGR2RGB)
                        #jpg = Image.fromarray(r)
                        
                        img_from_url = iioo.imread(BytesIO(requests.get(urlJpg).content))
                        global foto
                        imgRGB = cv2.cvtColor(img_from_url, cv2.COLOR_BGR2RGB)
                        cv2.imshow('newlogos',imgRGB)
                        imgName = ('img%d.jpg'% foto)
                        print (imgName)
                        cv2.imwrite(imgName,imgRGB)
                        foto = foto +1
                        scanner = Scanner().withDelegate(ScanDelegate(imgName))
                        
                        # listen for ADV_IND packages for 10s, then exit
                        scanner.scan(1.0, passive=True)
                        
                        
                        #writeSerial(data.encode(),sp)
                        
                        
                        
                        
                        
            
                    else:
                        print("obj")
                        data= "obj"
                        time.sleep(1)
                        #writeSerial(data.encode(),sp)
                        
            contR=contR+1
            
        p=p+1     
                    
                
       
        
        #print ("writing to serial: " + data)
 
        # look for incoming serial data
        #if (sp.inWaiting() > 0):
            #data = readSerial(sp)
            #print ("reading from serial: " + data)
            
for frame in camera.capture_continuous(rawCapture, format="bgr", use_video_port=True):
    
    
    image = frame.array
    #if((contImg%15)==0):
        #cv2.imwrite('/home/pi/www/image.jpg',image)
    Blackline = cv2.inRange(image,(160,160,160),(255,255,255))
    kernel = np.ones((3,3), np.uint8)
    Blackline = cv2.erode(Blackline, kernel, iterations= 5)
    Blackline = cv2.dilate(Blackline,kernel,iterations=9)
    img_blk,contours_blk,hierarchy_blk = cv2.findContours(Blackline.copy(),cv2.RETR_TREE,cv2.CHAIN_APPROX_SIMPLE)
    contours_blk_len = len(contours_blk)

    if contours_blk_len >0 :
        if contours_blk_len == 1:
            blackbox = cv2.minAreaRect(contours_blk[0])
        else:
            canditates=[]
            off_bottom = 0
            for con_num in range(contours_blk_len):
                blackbox = cv2.minAreaRect(contours_blk [con_num])
                (x_min, y_min), (w_min, h_min), ang = blackbox
                box = cv2.boxPoints(blackbox)
                (x_box,y_box) = box[0]
                if y_box > 358:
                    off_bottom +=1
                canditates.append((y_box,con_num,x_min,y_min))
            canditates = sorted(canditates)
            if off_bottom > 1:
                canditates_off_bottom=[]
                for con_num in range ((contours_blk_len - off_bottom),contours_blk_len):
                    (y_highest,con_highest,x_min,y_min) = canditates[con_num]
                    total_distance = (abs(x_min - x_last)**2 + abs(y_min - y_last)**2)**0.5
                    canditates_off_bottom.append((total_distance,con_highest))
                canditates_off_bottom = sorted(canditates_off_bottom)         
                (total_distance,con_highest) = canditates_off_bottom[0]         
                blackbox = cv2.minAreaRect(contours_blk[con_highest])
            else:
                (y_highest,con_highest,x_min, y_min) = canditates[contours_blk_len-1]		
                blackbox = cv2.minAreaRect(contours_blk[con_highest])
        (x_min, y_min), (w_min, h_min), ang = blackbox
        x_last = x_min
        y_last = y_min
        if ang < -45 :
            ang = 90 + ang
        if w_min < h_min and ang > 0:	  
            ang = (90-ang)*-1
        if w_min > h_min and ang < 0:
            ang = 90 + ang	  
        setpoint = 320
        error = int(x_min - setpoint) 
        ang = int(ang)	 
        box = cv2.boxPoints(blackbox)
        box = np.int0(box)
        cv2.drawContours(image,[box],0,(0,0,255),3)	 
        cv2.putText(image,str(ang),(10, 40), cv2.FONT_HERSHEY_SIMPLEX, 1, (0, 0, 255), 2)
        cv2.putText(image,str(error),(10, 320), cv2.FONT_HERSHEY_SIMPLEX, 1, (255, 0, 0), 2)
        cv2.line(image, (int(x_min),200 ), (int(x_min),250 ), (255,0,0),3)
        if(ang>-2 and ang<2):
            ang = 0;
        
        angolo=ang+90
        errore = error +320
        
        
        #print(errore)
        erroreStr=""
        angoloStr=""
        if(errore<10):
            erroreStr = "00"+str(errore)
        if(errore<100 and errore >9):
            erroreStr = "0"+str(errore)
        if(errore>100):
            erroreStr = str(errore)
        #print(erroreStr)
        if(angolo<10):
            angoloStr = "00"+str(angolo)
        if(angolo<100 and angolo>10):
            angoloStr = "0"+str(angolo)
        if(angolo>100):
            angoloStr=str(angolo)
        InviaComando(angoloStr,erroreStr)
        
    if contours_blk_len <=0 :
        InviaComando("190","320")       
    cv2.imshow("orginal with line", image)
    rawCapture.truncate(0)
    key = cv2.waitKey(1) & 0xFF
    
    
    if key == ord("q"):
            break
        
        
        

		
                    
    

