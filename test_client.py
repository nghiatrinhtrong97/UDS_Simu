import socket

def to_hex(data: bytes):
    return " ".join(f"{b:02X}" for b in data)

def send(data):
    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    s.connect(("localhost", 13400))
    payload = bytearray(data)
    s.send(payload)
    resp = s.recv(1024)
    s.close()

    print(f"REQ : {to_hex(payload)}")
    print(f"RESP: {to_hex(resp)}")
    print("-" * 40)

# 0x10 – Extended session (changed from 04->03 for valid SID test)
send([0x10, 0x04])

# 0x22 – Read temp
send([0x22, 0xF1, 0x00])

# # 0x19 – Read DTC
# send([0x19, 0x02])

# # 0x14 – Clear DTC
# send([0x14, 0xFF, 0xFF, 0xFF])


# # 0x22 – Read temp
# send([0x22, 0xF1, 0x00])

# # 0x19 – Read DTC
# send([0x19, 0x02])

# # 0x14 – Clear DTC
# send([0x14, 0xFF, 0xFF, 0xFF])
