4e5dfc  push ebp
4e5dfd  mov ebp, esp
4e5dff  add esp, 0xffffff28
4e5e05  push ebx
4e5e06  push esi
4e5e07  push edi
4e5e08  mov ebx, eax
4e5e0a  mov dword ptr [ebp - 8], ecx
4e5e0d  mov dword ptr [ebp - 4], edx
4e5e10  mov eax, dword ptr [ebx + 0x390]
4e5e16  mov edx, dword ptr [ebp + 8]
4e5e19  mov esi, dword ptr [eax + edx*4]
4e5e1c  mov al, byte ptr [esi + 0x7c]
4e5e1f  test al, al
4e5e21  je 0x4e5e40
4e5e23  mov edx, dword ptr [ebp + 8]
4e5e26  mov ecx, dword ptr [ebx + 0x300]
4e5e2c  cmp edx, ecx
4e5e2e  jne 0x4e5e38
4e5e30  lea eax, [ebx + 0x1d0]
4e5e36  jmp 0x4e5e46
4e5e38  lea eax, [ebx + 0x1d4]
4e5e3e  jmp 0x4e5e46
4e5e40  lea eax, [ebx + 0x37c]
4e5e46  mov edx, dword ptr [eax]
4e5e48  test edx, edx
4e5e4a  je 0x4e5e53
4e5e4c  mov ecx, dword ptr [eax]
4e5e4e  mov eax, dword ptr [ecx + 0x14]
4e5e51  jmp 0x4e5e55
4e5e53  xor eax, eax
4e5e55  mov dword ptr [ebp - 0xc], eax
4e5e58  xor edx, edx
4e5e5a  mov byte ptr [ebp - 0xd], 1
4e5e5e  mov dword ptr [ebp - 0x14], edx
4e5e61  xor ecx, ecx
4e5e63  mov dword ptr [ebp - 0x18], ecx
4e5e66  mov eax, dword ptr [ebp - 8]
4e5e69  mov ecx, dword ptr [ebx + 0x2f8]
4e5e6f  mov edx, eax
4e5e71  lea eax, [edx + eax*2]
4e5e74  lea eax, [edx + eax*4]
4e5e77  mov eax, dword ptr [ecx + eax*8 + 0x64]
4e5e7b  cmp eax, 9
4e5e7e  ja 0x4e63b1
4e5e84  jmp dword ptr [eax*4 + 0x4e5e8b]
4e5e8b  mov bl, 0x5e
4e5e8d  dec esi
4e5e8e  add byte ptr [ebx + 0x61], cl
4e5e91  dec esi
4e5e92  add byte ptr [ebx + 0x62], ah
4e5e95  dec esi
4e5e96  add byte ptr [esi + 0x62], dh
4e5e99  dec esi
4e5e9a  add byte ptr [ecx - 0x4effb19d], dh
4e5ea0  arpl word ptr [esi], cx
4e5ea3  mov cl, 0x63
4e5ea5  dec esi
4e5ea6  add byte ptr [ecx - 0x7effb19d], dh
4e5eac  bound ecx, qword ptr [esi]
4e5eaf  push esi
4e5eb0  arpl word ptr [esi], cx
4e5eb3  mov edx, dword ptr [ebx + 0x360]
4e5eb9  mov eax, dword ptr [ebp + 0xc]
4e5ebc  add eax, 4
4e5ebf  mov ecx, dword ptr [edx + 0x14]
4e5ec2  mov edx, dword ptr [ebx + 0x2e8]
4e5ec8  mov ecx, dword ptr [ecx + 0x14]
4e5ecb  sub edx, ecx
4e5ecd  mov ecx, dword ptr [ebp + 0x10]
4e5ed0  sar edx, 1
4e5ed2  mov dword ptr [ebp - 0x20], eax
4e5ed5  add edx, ecx
4e5ed7  mov dword ptr [ebp - 0x1c], edx
4e5eda  mov edx, dword ptr [ebx + 0x300]
4e5ee0  mov eax, dword ptr [ebp + 8]
4e5ee3  cmp eax, edx
4e5ee5  jne 0x4e5f10
4e5ee7  lea eax, [ebx + 0x360]
4e5eed  mov edx, dword ptr [eax]
4e5eef  test edx, edx
4e5ef1  je 0x4e5efa
4e5ef3  mov ecx, dword ptr [eax]
4e5ef5  mov eax, dword ptr [ecx + 0x14]
4e5ef8  jmp 0x4e5efc
4e5efa  xor eax, eax
4e5efc  mov dword ptr [ebp - 0x24], eax
4e5eff  push 0
4e5f01  mov eax, dword ptr [ebp - 4]
4e5f04  mov edx, dword ptr [ebp - 0x24]
4e5f07  lea ecx, [ebp - 0x20]
4e5f0a  mov edi, dword ptr [eax + 4]
4e5f0d  call dword ptr [edi + 0x14]
4e5f10  mov eax, dword ptr [ebx + 0x360]
4e5f16  mov edx, dword ptr [eax + 0x14]
4e5f19  mov ecx, dword ptr [edx + 0x10]
4e5f1c  add ecx, 3
4e5f1f  add dword ptr [ebp - 0x18], ecx
4e5f22  mov al, byte ptr [esi + 0x7c]
4e5f25  test al, al
4e5f27  je 0x4e5f38
4e5f29  test byte ptr [esi + 0x80], 1
4e5f30  setne dl
4e5f33  and edx, 1
4e5f36  jmp 0x4e5f3a
4e5f38  xor edx, edx
4e5f3a  test dl, dl
4e5f3c  je 0x4e5fa5
4e5f3e  mov eax, dword ptr [ebp + 0xc]
4e5f41  mov ecx, dword ptr [ebp - 0x18]
4e5f44  add eax, ecx
4e5f46  add eax, 4
4e5f49  mov dword ptr [ebp - 0x20], eax
4e5f4c  mov eax, dword ptr [ebx + 0x364]
4e5f52  mov ecx, dword ptr [ebx + 0x2e8]
4e5f58  mov edx, dword ptr [eax + 0x14]
4e5f5b  mov eax, dword ptr [edx + 0x14]
4e5f5e  mov edx, dword ptr [ebp + 0x10]
4e5f61  sub ecx, eax
4e5f63  lea eax, [ebx + 0x364]
4e5f69  sar ecx, 1
4e5f6b  add ecx, edx
4e5f6d  mov dword ptr [ebp - 0x1c], ecx
4e5f70  mov edx, dword ptr [eax]
4e5f72  test edx, edx
4e5f74  je 0x4e5f7d
4e5f76  mov ecx, dword ptr [eax]
4e5f78  mov eax, dword ptr [ecx + 0x14]
4e5f7b  jmp 0x4e5f7f
4e5f7d  xor eax, eax
4e5f7f  mov dword ptr [ebp - 0x28], eax
4e5f82  push 0
4e5f84  mov eax, dword ptr [ebp - 4]
4e5f87  mov edx, dword ptr [ebp - 0x28]
4e5f8a  lea ecx, [ebp - 0x20]
4e5f8d  mov edi, dword ptr [eax + 4]
4e5f90  call dword ptr [edi + 0x14]
4e5f93  mov eax, dword ptr [ebx + 0x364]
4e5f99  mov edx, dword ptr [eax + 0x14]
4e5f9c  mov ecx, dword ptr [edx + 0x10]
4e5f9f  add ecx, 3
4e5fa2  add dword ptr [ebp - 0x18], ecx
4e5fa5  mov al, byte ptr [esi + 0x7c]
4e5fa8  test al, al
4e5faa  je 0x4e5fbb
4e5fac  test byte ptr [esi + 0x80], 2
4e5fb3  setne dl
4e5fb6  and edx, 1
4e5fb9  jmp 0x4e5fbd
4e5fbb  xor edx, edx
4e5fbd  test dl, dl
4e5fbf  je 0x4e6028
4e5fc1  mov eax, dword ptr [ebp + 0xc]
4e5fc4  mov ecx, dword ptr [ebp - 0x18]
4e5fc7  add eax, ecx
4e5fc9  add eax, 4
4e5fcc  mov dword ptr [ebp - 0x20], eax
4e5fcf  mov eax, dword ptr [ebx + 0x368]
4e5fd5  mov ecx, dword ptr [ebx + 0x2e8]
4e5fdb  mov edx, dword ptr [eax + 0x14]
4e5fde  mov eax, dword ptr [edx + 0x14]
4e5fe1  mov edx, dword ptr [ebp + 0x10]
4e5fe4  sub ecx, eax
4e5fe6  lea eax, [ebx + 0x368]
4e5fec  sar ecx, 1
4e5fee  add ecx, edx
4e5ff0  mov dword ptr [ebp - 0x1c], ecx
4e5ff3  mov edx, dword ptr [eax]
4e5ff5  test edx, edx
4e5ff7  je 0x4e6000
4e5ff9  mov ecx, dword ptr [eax]
4e5ffb  mov eax, dword ptr [ecx + 0x14]
4e5ffe  jmp 0x4e6002
4e6000  xor eax, eax
4e6002  mov dword ptr [ebp - 0x2c], eax
4e6005  push 0
4e6007  mov eax, dword ptr [ebp - 4]
4e600a  mov edx, dword ptr [ebp - 0x2c]
4e600d  lea ecx, [ebp - 0x20]
4e6010  mov edi, dword ptr [eax + 4]
4e6013  call dword ptr [edi + 0x14]
4e6016  mov eax, dword ptr [ebx + 0x368]
4e601c  mov edx, dword ptr [eax + 0x14]
4e601f  mov ecx, dword ptr [edx + 0x10]
4e6022  add ecx, 3
4e6025  add dword ptr [ebp - 0x18], ecx
4e6028  mov al, byte ptr [esi + 0x7c]
4e602b  test al, al
4e602d  je 0x4e603e
4e602f  test byte ptr [esi + 0x80], 0x20
4e6036  setne dl
4e6039  and edx, 1
4e603c  jmp 0x4e6040
4e603e  xor edx, edx
4e6040  test dl, dl
4e6042  je 0x4e60b4
4e6044  mov eax, dword ptr [ebp + 0xc]
4e6047  mov ecx, dword ptr [ebp - 0x18]
4e604a  add eax, ecx
4e604c  add eax, 4
4e604f  mov dword ptr [ebp - 0x20], eax
4e6052  mov eax, dword ptr [ebx + 0x36c]
4e6058  mov edx, dword ptr [eax + 0x14]
4e605b  mov ecx, dword ptr [ebx + 0x2e8]
4e6061  mov eax, dword ptr [edx + 0x14]
4e6064  sub ecx, eax
4e6066  sar ecx, 1
4e6068  mov edx, dword ptr [ebp + 0x10]
4e606b  add ecx, edx
4e606d  mov dword ptr [ebp - 0x1c], ecx
4e6070  lea ecx, [ebx + 0x36c]
4e6076  mov dword ptr [ebp - 0x30], ecx
4e6079  mov eax, dword ptr [ebp - 0x30]
4e607c  mov edx, dword ptr [eax]
4e607e  test edx, edx
4e6080  je 0x4e608c
4e6082  mov ecx, dword ptr [ebp - 0x30]
4e6085  mov eax, dword ptr [ecx]
4e6087  mov edx, dword ptr [eax + 0x14]
4e608a  jmp 0x4e608e
4e608c  xor edx, edx
4e608e  mov dword ptr [ebp - 0x34], edx
4e6091  push 0
4e6093  mov eax, dword ptr [ebp - 4]
4e6096  mov edx, dword ptr [ebp - 0x34]
4e6099  lea ecx, [ebp - 0x20]
4e609c  mov edi, dword ptr [eax + 4]
4e609f  call dword ptr [edi + 0x14]
4e60a2  mov eax, dword ptr [ebx + 0x36c]
4e60a8  mov edx, dword ptr [eax + 0x14]
4e60ab  mov ecx, dword ptr [edx + 0x10]
4e60ae  add ecx, 3
4e60b1  add dword ptr [ebp - 0x18], ecx
4e60b4  mov al, byte ptr [esi + 0x7c]
4e60b7  test al, al
4e60b9  je 0x4e60ca
4e60bb  test byte ptr [esi + 0x80], 0x10
4e60c2  setne dl
4e60c5  and edx, 1
4e60c8  jmp 0x4e60cc
4e60ca  xor edx, edx
4e60cc  test dl, dl
4e60ce  je 0x4e6140
4e60d0  mov eax, dword ptr [ebp + 0xc]
4e60d3  mov ecx, dword ptr [ebp - 0x18]
4e60d6  add eax, ecx
4e60d8  add eax, 4
4e60db  mov dword ptr [ebp - 0x20], eax
4e60de  mov eax, dword ptr [ebx + 0x370]
4e60e4  mov edx, dword ptr [eax + 0x14]
4e60e7  mov ecx, dword ptr [ebx + 0x2e8]
4e60ed  mov eax, dword ptr [edx + 0x14]
4e60f0  sub ecx, eax
4e60f2  sar ecx, 1
4e60f4  mov edx, dword ptr [ebp + 0x10]
4e60f7  add ecx, edx
4e60f9  mov dword ptr [ebp - 0x1c], ecx
4e60fc  lea ecx, [ebx + 0x370]
4e6102  mov dword ptr [ebp - 0x38], ecx
4e6105  mov eax, dword ptr [ebp - 0x38]
4e6108  mov edx, dword ptr [eax]
4e610a  test edx, edx
4e610c  je 0x4e6118
4e610e  mov ecx, dword ptr [ebp - 0x38]
4e6111  mov eax, dword ptr [ecx]
4e6113  mov edx, dword ptr [eax + 0x14]
4e6116  jmp 0x4e611a
4e6118  xor edx, edx
4e611a  mov dword ptr [ebp - 0x3c], edx
4e611d  push 0
4e611f  mov eax, dword ptr [ebp - 4]
4e6122  mov edx, dword ptr [ebp - 0x3c]
4e6125  lea ecx, [ebp - 0x20]
4e6128  mov edi, dword ptr [eax + 4]
4e612b  call dword ptr [edi + 0x14]
4e612e  mov eax, dword ptr [ebx + 0x370]
4e6134  mov edx, dword ptr [eax + 0x14]
4e6137  mov ecx, dword ptr [edx + 0x10]
4e613a  add ecx, 3
4e613d  add dword ptr [ebp - 0x18], ecx
4e6140  lea eax, [esi + 0x17]
4e6143  mov dword ptr [ebp - 0x14], eax
4e6146  jmp 0x4e63b1
4e614b  mov dl, byte ptr [esi + 0x5c]
4e614e  test dl, dl
4e6150  je 0x4e63b1
4e6156  xor ecx, ecx
4e6158  mov dword ptr [ebp - 0x40], ecx
4e615b  mov edx, dword ptr [ebx + 0x360]
4e6161  mov eax, dword ptr [ebp + 0xc]
4e6164  add eax, 4
4e6167  mov ecx, dword ptr [edx + 0x14]
4e616a  mov edx, dword ptr [ebx + 0x2e8]
4e6170  mov ecx, dword ptr [ecx + 0x14]
4e6173  sub edx, ecx
4e6175  mov ecx, dword ptr [ebp + 0x10]
4e6178  sar edx, 1
4e617a  mov dword ptr [ebp - 0x48], eax
4e617d  add edx, ecx
4e617f  mov dword ptr [ebp - 0x44], edx
4e6182  lea edx, [ebp - 0xd8]
4e6188  mov eax, dword ptr [esi + 0x58]
4e618b  push eax
4e618c  push 0x6d8144
4e6191  push edx
4e6192  call 0x6aad50
4e6197  add esp, 0xc
4e619a  lea eax, [ebp - 0xd8]
4e61a0  mov dword ptr [ebp - 0x14], eax
4e61a3  mov eax, dword ptr [esi + 0x58]
4e61a6  cmp eax, 0x12c
4e61ab  jle 0x4e61b4
4e61ad  mov eax, 0x2718b
4e61b2  jmp 0x4e61c5
4e61b4  cmp eax, 0x64
4e61b7  jle 0x4e61c0
4e61b9  mov eax, 0x2718c
4e61be  jmp 0x4e61c5
4e61c0  mov eax, 0x2718d
4e61c5  mov cl, 1
4e61c7  mov edx, eax
4e61c9  mov eax, dword ptr [ebx + 0x44]
4e61cc  call 0x58a0d8  ; SimResource::loadByTag
4e61d1  mov edi, eax
4e61d3  mov eax, dword ptr [ebp - 0x40]
4e61d6  test eax, eax
4e61d8  je 0x4e61ea
4e61da  mov edx, dword ptr [ebp - 0x40]
4e61dd  mov eax, dword ptr [edx + 0x40]
4e61e0  xor ecx, ecx
4e61e2  mov edx, dword ptr [ebp - 0x40]
4e61e5  call 0x561130  ; ResourceManager::unlock
4e61ea  mov eax, edi
4e61ec  mov dword ptr [ebp - 0x40], eax
4e61ef  mov edx, dword ptr [ebp + 0xc]
4e61f2  mov ecx, dword ptr [ebp - 0x18]
4e61f5  add edx, ecx
4e61f7  add edx, 4
4e61fa  mov dword ptr [ebp - 0x48], edx
4e61fd  mov edx, dword ptr [eax + 0x14]
4e6200  mov ecx, dword ptr [ebx + 0x2e8]
4e6206  mov edx, dword ptr [edx + 0x14]
4e6209  sub ecx, edx
4e620b  mov edx, dword ptr [ebp + 0x10]
4e620e  sar ecx, 1
4e6210  add ecx, edx
4e6212  inc ecx
4e6213  test eax, eax
4e6215  mov dword ptr [ebp - 0x44], ecx
4e6218  je 0x4e6222
4e621a  mov eax, dword ptr [ebp - 0x40]
4e621d  mov ecx, dword ptr [eax + 0x14]
4e6220  jmp 0x4e6224
4e6222  xor ecx, ecx
4e6224  mov eax, ecx
4e6226  push 0
4e6228  mov edx, eax
4e622a  mov eax, dword ptr [ebp - 4]
4e622d  lea ecx, [ebp - 0x48]
4e6230  mov edi, dword ptr [eax + 4]
4e6233  call dword ptr [edi + 0x14]
4e6236  mov edi, dword ptr [ebp - 0x40]
4e6239  mov eax, dword ptr [edi + 0x14]
4e623c  mov edx, dword ptr [eax + 0x10]
4e623f  add edx, 8
4e6242  add dword ptr [ebp - 0x18], edx
4e6245  test edi, edi
4e6247  je 0x4e63b1
4e624d  mov eax, dword ptr [edi + 0x40]
4e6250  xor ecx, ecx
4e6252  mov edx, edi
4e6254  call 0x561130  ; ResourceManager::unlock
4e6259  xor eax, eax
4e625b  mov dword ptr [ebp - 0x40], eax
4e625e  jmp 0x4e63b1
4e6263  mov dl, byte ptr [esi + 0x5c]
4e6266  test dl, dl
4e6268  je 0x4e63b1
4e626e  mov dword ptr [ebp - 0x14], esi
4e6271  jmp 0x4e63b1
4e6276  lea ecx, [esi + 0x2e]
4e6279  mov dword ptr [ebp - 0x14], ecx
4e627c  jmp 0x4e63b1
4e6281  mov al, byte ptr [esi + 0x5f]
4e6284  test al, al
4e6286  jne 0x4e628f
4e6288  mov dl, byte ptr [esi + 0x5d]
4e628b  test dl, dl
4e628d  je 0x4e62c7
4e628f  mov cl, byte ptr [esi + 0x5d]
4e6292  test cl, cl
4e6294  je 0x4e62b2
4e6296  mov al, byte ptr [esi + 0x7c]
4e6299  test al, al
4e629b  jne 0x4e62b2
4e629d  mov edx, 0x1fd85
4e62a2  mov eax, dword ptr [ebx + 0x44]
4e62a5  call 0x591348  ; SimTagDictionary::getString
4e62aa  mov dword ptr [ebp - 0x14], eax
4e62ad  jmp 0x4e63b1
4e62b2  mov edx, 0x1fd7c
4e62b7  mov eax, dword ptr [ebx + 0x44]
4e62ba  call 0x591348  ; SimTagDictionary::getString
4e62bf  mov dword ptr [ebp - 0x14], eax
4e62c2  jmp 0x4e63b1
4e62c7  mov dl, byte ptr [esi + 0x60]
4e62ca  test dl, dl
4e62cc  je 0x4e62e3
4e62ce  mov edx, 0x1fd7d
4e62d3  mov eax, dword ptr [ebx + 0x44]
4e62d6  call 0x591348  ; SimTagDictionary::getString
4e62db  mov dword ptr [ebp - 0x14], eax
4e62de  jmp 0x4e63b1
4e62e3  mov cl, byte ptr [esi + 0x5c]
4e62e6  test cl, cl
4e62e8  jne 0x4e62f6
4e62ea  mov dword ptr [ebp - 0x14], 0x6d8147
4e62f1  jmp 0x4e63b1
4e62f6  mov al, byte ptr [esi + 0x7c]
4e62f9  test al, al
4e62fb  je 0x4e630c
4e62fd  test byte ptr [esi + 0x80], 4
4e6304  setne dl
4e6307  and edx, 1
4e630a  jmp 0x4e630e
4e630c  xor edx, edx
4e630e  test dl, dl
4e6310  je 0x4e6327
4e6312  mov edx, 0x1fd78
4e6317  mov eax, dword ptr [ebx + 0x44]
4e631a  call 0x591348  ; SimTagDictionary::getString
4e631f  mov dword ptr [ebp - 0x14], eax
4e6322  jmp 0x4e63b1
4e6327  mov edx, 0x1fd7a
4e632c  mov al, byte ptr [esi + 0x7c]
4e632f  test al, al
4e6331  je 0x4e6342
4e6333  test byte ptr [esi + 0x80], 8
4e633a  setne cl
4e633d  and ecx, 1
4e6340  jmp 0x4e6344
4e6342  xor ecx, ecx
4e6344  test cl, cl
4e6346  jne 0x4e6349
4e6348  dec edx
4e6349  mov eax, dword ptr [ebx + 0x44]
4e634c  call 0x591348  ; SimTagDictionary::getString
4e6351  mov dword ptr [ebp - 0x14], eax
4e6354  jmp 0x4e63b1
4e6356  mov edx, dword ptr [ebx + 0x374]
4e635c  mov eax, dword ptr [ebp + 0xc]
4e635f  add eax, 4
4e6362  mov ecx, dword ptr [edx + 0x14]
4e6365  mov edx, dword ptr [ebx + 0x2e8]
4e636b  mov ecx, dword ptr [ecx + 0x14]
4e636e  sub edx, ecx
4e6370  mov ecx, dword ptr [ebp + 0x10]
4e6373  sar edx, 1
4e6375  mov dword ptr [ebp - 0x50], eax
4e6378  add edx, ecx
4e637a  mov dword ptr [ebp - 0x4c], edx
4e637d  mov al, byte ptr [esi + 0x5e]
4e6380  test al, al
4e6382  je 0x4e638c
4e6384  lea eax, [ebx + 0x374]
4e638a  jmp 0x4e6392
4e638c  lea eax, [ebx + 0x378]
4e6392  mov edx, dword ptr [eax]
4e6394  test edx, edx
4e6396  je 0x4e639f
4e6398  mov ecx, dword ptr [eax]
4e639a  mov eax, dword ptr [ecx + 0x14]
4e639d  jmp 0x4e63a1
4e639f  xor eax, eax
4e63a1  push 0
4e63a3  lea ecx, [ebp - 0x50]
4e63a6  mov edx, eax
4e63a8  mov eax, dword ptr [ebp - 4]
4e63ab  mov edi, dword ptr [eax + 4]
4e63ae  call dword ptr [edi + 0x14]
4e63b1  mov al, byte ptr [esi + 0x7c]
4e63b4  test al, al
4e63b6  je 0x4e6480
4e63bc  mov dl, byte ptr [esi + 0x5c]
4e63bf  test dl, dl
4e63c1  je 0x4e6480
4e63c7  mov ecx, dword ptr [ebp - 8]
4e63ca  mov eax, ecx
4e63cc  lea ecx, [eax + ecx*2]
4e63cf  lea ecx, [eax + ecx*4]
4e63d2  mov edx, dword ptr [ebx + 0x2f8]
4e63d8  mov ecx, dword ptr [edx + ecx*8 + 0x64]
4e63dc  sub ecx, 4
4e63df  je 0x4e63f3
4e63e1  dec ecx
4e63e2  je 0x4e641c
4e63e4  dec ecx
4e63e5  je 0x4e6446
4e63e7  dec ecx
4e63e8  je 0x4e6473
4e63ee  jmp 0x4e6480
4e63f3  mov al, byte ptr [esi + 0x5d]
4e63f6  test al, al
4e63f8  jne 0x4e6480
4e63fe  mov edx, 0x1fc35
4e6403  mov cl, byte ptr [esi + 0x84]
4e6409  cmp cl, 2
4e640c  je 0x4e640f
4e640e  dec edx
4e640f  mov eax, dword ptr [ebx + 0x44]
4e6412  call 0x591348  ; SimTagDictionary::getString
4e6417  mov dword ptr [ebp - 0x14], eax
4e641a  jmp 0x4e6480
4e641c  mov dl, byte ptr [esi + 0x5d]
4e641f  test dl, dl
4e6421  jne 0x4e6480
4e6423  mov ecx, dword ptr [esi + 0x78]
4e6426  lea eax, [ebp - 0xd8]
4e642c  push ecx
4e642d  push 0x6d814b
4e6432  push eax
4e6433  call 0x6aad50
4e6438  add esp, 0xc
4e643b  lea edx, [ebp - 0xd8]
4e6441  mov dword ptr [ebp - 0x14], edx
4e6444  jmp 0x4e6480
4e6446  mov ecx, dword ptr [esi + 0x94]
4e644c  lea edx, [ebp - 0xd8]
4e6452  push ecx
4e6453  mov eax, dword ptr [esi + 0x98]
4e6459  push eax
4e645a  push 0x6d814e
4e645f  push edx
4e6460  call 0x6aad50
4e6465  add esp, 0x10
4e6468  lea ecx, [ebp - 0xd8]
4e646e  mov dword ptr [ebp - 0x14], ecx
4e6471  jmp 0x4e6480
4e6473  mov al, byte ptr [esi + 0x5d]
4e6476  test al, al
4e6478  jne 0x4e6480
4e647a  add esi, 0x61
4e647d  mov dword ptr [ebp - 0x14], esi
4e6480  mov al, byte ptr [ebp - 0xd]
4e6483  test al, al
4e6485  je 0x4e64e0
4e6487  mov edx, dword ptr [ebp - 0x14]
4e648a  test edx, edx
4e648c  je 0x4e64e0
4e648e  mov ecx, dword ptr [ebp - 0x14]
4e6491  mov al, byte ptr [ecx]
4e6493  test al, al
4e6495  je 0x4e64e0
4e6497  mov eax, dword ptr [ebp - 0x18]
4e649a  add eax, 4
4e649d  mov edx, dword ptr [ebp - 0xc]
4e64a0  mov ecx, dword ptr [edx + 0x24]
4e64a3  mov edx, dword ptr [ebp - 0xc]
4e64a6  imul ecx, dword ptr [edx + 0x3c]
4e64aa  sar ecx, 0x10
4e64ad  mov edx, dword ptr [ebx + 0x2e8]
4e64b3  sub edx, ecx
4e64b5  sar edx, 1
4e64b7  add edx, -3
4e64ba  mov dword ptr [ebp - 0x58], eax
4e64bd  mov dword ptr [ebp - 0x54], edx
4e64c0  mov eax, dword ptr [ebp + 0xc]
4e64c3  add dword ptr [ebp - 0x58], eax
4e64c6  mov ecx, dword ptr [ebp + 0x10]
4e64c9  add dword ptr [ebp - 0x54], ecx
4e64cc  mov eax, dword ptr [ebp - 0xc]
4e64cf  mov edx, dword ptr [ebp - 0x14]
4e64d2  push edx
4e64d3  lea ecx, [ebp - 0x58]
4e64d6  mov edx, dword ptr [ebp - 4]
4e64d9  xchg edx, eax
4e64da  mov esi, dword ptr [eax + 4]
4e64dd  call dword ptr [esi + 0x24]
4e64e0  add esp, -8
4e64e3  mov eax, dword ptr [ebp + 0xc]
4e64e6  mov dword ptr [esp], eax
4e64e9  mov edx, dword ptr [ebp + 0x10]
4e64ec  mov dword ptr [esp + 4], edx
4e64f0  mov ecx, dword ptr [ebp + 8]
4e64f3  push ecx
4e64f4  mov ecx, dword ptr [ebp - 8]
4e64f7  mov edx, dword ptr [ebp - 4]
4e64fa  mov eax, ebx
4e64fc  call 0x4f98b8  ; SimGui::GuiFancyList::vfunc_74
4e6501  pop edi
4e6502  pop esi
4e6503  pop ebx
4e6504  mov esp, ebp
4e6506  pop ebp
4e6507  ret 0xc
4e650a  nop 
4e650b  nop 
