#!/usr/bin/env python3
"""Send PAPER_2024 MAYO1 commands to an Urbana operation bitstream."""
import argparse,struct
from pathlib import Path
import serial

def packet(command:int,message:bytes,payload:bytes)->bytes:
    return b"M"+bytes([command])+struct.pack("<H",len(message))+message+payload
def exchange(port:str,baud:int,data:bytes,output_len:int)->bytes:
    with serial.Serial(port,baud,timeout=180) as link:
        link.reset_input_buffer();link.write(data);link.flush()
        header=link.read(2)
        if len(header)!=2 or header[0]!=0xA5:raise RuntimeError(f"bad response {header.hex()}")
        if header[1]!=1:raise RuntimeError("FPGA operation failed")
        result=link.read(output_len)
        if len(result)!=output_len:raise RuntimeError(f"short response {len(result)}/{output_len}")
        return result
def main():
    p=argparse.ArgumentParser();p.add_argument("operation",choices=["keygen","sign","verify"]);p.add_argument("--port",required=True);p.add_argument("--baud",type=int,default=115200)
    p.add_argument("--message",type=Path);p.add_argument("--sk",type=Path);p.add_argument("--pk",type=Path);p.add_argument("--signature",type=Path);p.add_argument("--randomizer",type=Path);p.add_argument("--output",type=Path)
    a=p.parse_args();msg=a.message.read_bytes() if a.message else b""
    if a.operation=="keygen":cmd,payload,n=1,a.sk.read_bytes(),1168
    elif a.operation=="sign":cmd,payload,n=2,a.sk.read_bytes()+a.randomizer.read_bytes(),321
    else:cmd,payload,n=3,a.pk.read_bytes()+a.signature.read_bytes(),0
    result=exchange(a.port,a.baud,packet(cmd,msg,payload),n)
    if a.output:a.output.write_bytes(result)
    print("valid" if a.operation=="verify" else f"received {len(result)} bytes")
if __name__=="__main__":main()
