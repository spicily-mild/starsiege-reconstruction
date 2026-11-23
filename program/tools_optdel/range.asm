538444  push ebx
538445  mov ebx, eax
538447  mov eax, ebx
538449  call 0x57f560  ; SimObject::SimObject
53844e  lea eax, [ebx + 0x4c]
538451  call 0x5b91cc  ; SimGui::Responder::Responder
538456  mov dword ptr [ebx], 0x6e0330
53845c  mov eax, ebx
53845e  mov dword ptr [ebx + 0x4c], 0x6e03b8
538465  mov dword ptr [ebx], 0x6e49fc
53846b  mov dword ptr [ebx + 0x4c], 0x6e4a88
538472  pop ebx
538473  ret 
538474  push ebx
538475  push esi
538476  push edi
538477  push ebp
538478  mov eax, dword ptr [eax + 0x58]
53847b  call 0x5b44dc  ; SimGui::Canvas::getContentControl
538480  mov ebp, eax
538482  xor esi, esi
538484  mov edi, 0x6e3d1c
538489  mov ebx, 0x6e3d10
53848e  mov edx, dword ptr [ebx]
538490  mov eax, ebp
538492  call 0x5ba768  ; SimGui::Control::findControlWithTag
538497  test eax, eax
538499  je 0x5384b8
53849b  test byte ptr [eax + 0x190], 1
5384a2  setne cl
5384a5  and ecx, 1
5384a8  test ecx, ecx
5384aa  setne al
5384ad  and eax, 1
5384b0  test al, al
5384b2  je 0x5384b8
5384b4  mov eax, dword ptr [edi]
5384b6  jmp 0x5384c9
5384b8  inc esi
5384b9  add edi, 4
5384bc  add ebx, 4
5384bf  cmp esi, 3
5384c2  jl 0x53848e
5384c4  mov eax, dword ptr [0x6e3d1c]
5384c9  pop ebp
5384ca  pop edi
5384cb  pop esi
5384cc  pop ebx
5384cd  ret 
5384ce  nop 
5384cf  nop 
5384d0  push ebx
5384d1  push esi
5384d2  push edi
5384d3  push ecx
5384d4  mov dword ptr [esp], edx
5384d7  mov eax, dword ptr [eax + 0x58]
5384da  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5384df  mov edi, eax
5384e1  xor esi, esi
5384e3  mov ebx, 0x6e3d28
5384e8  mov edx, dword ptr [ebx]
5384ea  mov eax, edi
5384ec  call 0x5ba768  ; SimGui::Control::findControlWithTag
5384f1  test eax, eax
5384f3  je 0x53850a
5384f5  mov edx, dword ptr [ebx]
5384f7  mov ecx, dword ptr [esp]
5384fa  cmp ecx, edx
5384fc  mov ecx, dword ptr [eax]
5384fe  sete dl
538501  and edx, 1
538504  call dword ptr [ecx + 0x9c]
53850a  inc esi
53850b  add ebx, 4
53850e  cmp esi, 3
538511  jl 0x5384e8
538513  mov eax, edi
538515  call 0x5baf8c  ; SimGui::Control::setUpdate
53851a  pop edx
53851b  pop edi
53851c  pop esi
53851d  pop ebx
53851e  ret 
53851f  nop 
538520  push ebx
538521  push esi
538522  push edi
538523  push ebp
538524  push ecx
538525  mov eax, dword ptr [eax + 0x58]
538528  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53852d  mov dword ptr [esp], eax
538530  xor edi, edi
538532  mov esi, 0x6e3d34
538537  mov edx, dword ptr [esi]
538539  mov eax, dword ptr [esp]
53853c  call 0x5ba768  ; SimGui::Control::findControlWithTag
538541  mov ebp, eax
538543  test ebp, ebp
538545  je 0x53858d
538547  mov ebx, dword ptr [ebp + 0x58]
53854a  jmp 0x53857c
53854c  push 0
53854e  push 0x4c8530
538553  push 0x40246c
538558  mov eax, dword ptr [ebx]
53855a  test eax, eax
53855c  je 0x538564
53855e  mov edx, dword ptr [ebx]
538560  mov ecx, dword ptr [edx]
538562  jmp 0x538566
538564  xor ecx, ecx
538566  push ecx
538567  push eax
538568  call 0x6a9464
53856d  add esp, 0x14
538570  test eax, eax
538572  je 0x538579
538574  call 0x4de440
538579  add ebx, 4
53857c  lea eax, [ebp + 0x4c]
53857f  mov edx, dword ptr [eax]
538581  shl edx, 2
538584  mov eax, dword ptr [eax + 0xc]
538587  add edx, eax
538589  cmp ebx, edx
53858b  jb 0x53854c
53858d  inc edi
53858e  add esi, 4
538591  cmp edi, 2
538594  jl 0x538537
538596  pop edx
538597  pop ebp
538598  pop edi
538599  pop esi
53859a  pop ebx
53859b  ret 
53859c  push ebx
53859d  push esi
53859e  mov esi, eax
5385a0  push edi
5385a1  push ebp
5385a2  mov ebp, edx
5385a4  mov eax, dword ptr [esi + 0x58]
5385a7  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5385ac  mov edi, eax
5385ae  mov edx, ebp
5385b0  mov eax, edi
5385b2  call 0x5ba768  ; SimGui::Control::findControlWithTag
5385b7  mov ebx, eax
5385b9  push 0
5385bb  push 0x4c917c
5385c0  push 0x40bcd0
5385c5  test ebx, ebx
5385c7  je 0x5385cd
5385c9  mov ecx, dword ptr [ebx]
5385cb  jmp 0x5385cf
5385cd  xor ecx, ecx
5385cf  push ecx
5385d0  push ebx
5385d1  call 0x6a9464
5385d6  add esp, 0x14
5385d9  mov ebx, eax
5385db  test ebx, ebx
5385dd  je 0x5385fd
5385df  mov al, byte ptr [ebx + 0x1b4]
5385e5  test al, al
5385e7  je 0x5385f3
5385e9  mov eax, ebx
5385eb  mov edx, dword ptr [eax]
5385ed  call dword ptr [edx + 0xd0]
5385f3  mov eax, dword ptr [esi + 0x58]
5385f6  mov edx, ebx
5385f8  call 0x5b443c  ; SimGui::Canvas::makeFirstResponder
5385fd  pop ebp
5385fe  pop edi
5385ff  pop esi
538600  pop ebx
538601  ret 
538602  nop 
538603  nop 
538604  push ebx
538605  mov ebx, eax
538607  mov eax, dword ptr [ebx + 0x58]
53860a  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53860f  mov edx, 0x2315d
538614  call 0x5ba768  ; SimGui::Control::findControlWithTag
538619  call 0x4dd3a8
53861e  call 0x4e388c
538623  pop ebx
538624  ret 
538625  nop 
538626  nop 
538627  nop 
538628  push ebx
538629  mov ebx, eax
53862b  push esi
53862c  push edi
53862d  mov eax, dword ptr [ebx + 0x58]
538630  call 0x5b44dc  ; SimGui::Canvas::getContentControl
538635  mov edx, 0x1fd8c
53863a  call 0x5ba768  ; SimGui::Control::findControlWithTag
53863f  mov esi, eax
538641  mov eax, esi
538643  call 0x4dd3a8
538648  mov edi, eax
53864a  mov edx, 0x6e3d8b
53864f  mov eax, dword ptr [0x6fb57c]
538654  call 0x5d44d8  ; CMDConsole::getVariable
538659  mov edx, eax
53865b  xor eax, eax
53865d  test edx, edx
53865f  je 0x53866d
538661  cmp byte ptr [edx], 0
538664  je 0x53866d
538666  mov eax, edi
538668  call 0x4e3280
53866d  cmp eax, -1
538670  jg 0x538674
538672  xor eax, eax
538674  mov edx, eax
538676  mov eax, edi
538678  call 0x4e3838
53867d  mov eax, esi
53867f  call 0x4dd3b8
538684  mov eax, ebx
538686  call 0x539ddc
53868b  pop edi
53868c  pop esi
53868d  pop ebx
53868e  ret 
53868f  nop 
538690  push ebx
538691  mov ebx, eax
538693  push esi
538694  push edi
538695  mov eax, dword ptr [ebx + 0x58]
538698  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53869d  mov edx, 0x1fd8c
5386a2  call 0x5ba768  ; SimGui::Control::findControlWithTag
5386a7  mov esi, eax
5386a9  mov eax, esi
5386ab  call 0x4dd3a8
5386b0  mov edi, eax
5386b2  mov edx, 0x1fd8d
5386b7  mov eax, dword ptr [ebx + 0x44]
5386ba  call 0x591348  ; SimTagDictionary::getString
5386bf  mov edx, eax
5386c1  mov eax, edi
5386c3  call 0x4e3280
5386c8  cmp eax, -1
5386cb  jg 0x5386cf
5386cd  xor eax, eax
5386cf  mov edx, eax
5386d1  mov eax, edi
5386d3  call 0x4e3838
5386d8  mov eax, esi
5386da  call 0x4dd3b8
5386df  pop edi
5386e0  pop esi
5386e1  pop ebx
5386e2  ret 
5386e3  nop 
5386e4  push ebx
5386e5  push esi
5386e6  push edi
5386e7  push ebp
5386e8  add esp, 0xfffffbf0
5386ee  mov esi, ecx
5386f0  mov edi, edx
5386f2  mov ebx, eax
5386f4  mov eax, esi
5386f6  cmp eax, 0x1ff30
5386fb  jg 0x5387b9
538701  je 0x538dbd
538707  cmp eax, 0x1fc9c
53870c  jg 0x538768
53870e  je 0x538c97
538714  cmp eax, 0x1fc80
538719  jg 0x53874a
53871b  je 0x538a60
538721  sub eax, 0x1fbdc
538726  je 0x538a82
53872c  dec eax
53872d  je 0x538b82
538733  sub eax, 0xa0
538738  je 0x538a37
53873e  dec eax
53873f  je 0x538a48
538745  jmp 0x539029
53874a  sub eax, 0x1fc99
53874f  je 0x538c46
538755  dec eax
538756  je 0x538c61
53875c  dec eax
53875d  je 0x538c7c
538763  jmp 0x539029
538768  cmp eax, 0x1fdc5
53876d  jg 0x538799
53876f  je 0x538d39
538775  sub eax, 0x1fc9d
53877a  je 0x538986
538780  sub eax, 0xee
538785  je 0x53890e
53878b  sub eax, 0x39
53878e  je 0x538d1e
538794  jmp 0x539029
538799  sub eax, 0x1feea
53879e  je 0x538d54
5387a4  dec eax
5387a5  je 0x538d6f
5387ab  sub eax, 0x44
5387ae  je 0x538d8a
5387b4  jmp 0x539029
5387b9  cmp eax, 0x23162
5387be  jg 0x53880f
5387c0  je 0x5389c2
5387c6  cmp eax, 0x2315e
5387cb  jg 0x5387f5
5387cd  je 0x5388ab
5387d3  sub eax, 0x1ff52
5387d8  je 0x538a71
5387de  sub eax, 0x3203
5387e3  je 0x538a15
5387e9  dec eax
5387ea  je 0x538a26
5387f0  jmp 0x539029
5387f5  sub eax, 0x2315f
5387fa  je 0x538860
5387fc  dec eax
5387fd  je 0x538ce8
538803  dec eax
538804  je 0x538d03
53880a  jmp 0x539029
53880f  add eax, 0xfffdce9b
538814  cmp eax, 0xe
538817  ja 0x539029
53881d  jmp dword ptr [eax*4 + 0x538824]
538824  add al, 0x8a
538826  push ebx
538827  add byte ptr [ecx], ch
538829  nop 
53882a  push ebx
53882b  add byte ptr [ecx], ch
53882d  nop 
53882e  push ebx
53882f  add byte ptr [ecx], ch
538831  nop 
538832  push ebx
538833  add byte ptr [ecx], ch
538835  nop 
538836  push ebx
538837  add ch, bl
538839  lea edx, [ebx]
53883c  pop ds
53883d  db 0x8f
53883e  push ebx
53883f  add byte ptr [ecx], ch
538841  nop 
538842  push ebx
538843  add byte ptr [ecx], ch
538845  nop 
538846  push ebx
538847  add byte ptr [ecx], ch
538849  nop 
53884a  push ebx
53884b  add byte ptr [ecx], ch
53884d  nop 
53884e  push ebx
53884f  add byte ptr [edx - 0x1dffac72], cl
538855  db 0x8f
538856  push ebx
538857  add byte ptr [edx - 0x32ffac74], dh
53885d  mov word ptr [ebx], ss
538860  mov eax, ebx
538862  call 0x53a4ac
538867  mov edx, 0x6e3d9e
53886c  xor ecx, ecx
53886e  mov eax, dword ptr [0x6fb57c]
538873  call 0x5d4420  ; CMDConsole::setBoolVariable
538878  call 0x53a35c
53887d  push 0
53887f  push 0
538881  mov edx, 0x6e3db7
538886  mov cl, 1
538888  mov eax, dword ptr [0x6fb57c]
53888d  call 0x5d4690  ; CMDConsole::evaluate
538892  mov eax, dword ptr [ebx + 0x58]
538895  mov ecx, 0x186c0
53889a  xor edx, edx
53889c  mov ebx, dword ptr [eax]
53889e  call dword ptr [ebx + 0x25c]
5388a4  xor eax, eax
5388a6  jmp 0x539035
5388ab  mov eax, ebx
5388ad  call 0x53a4ac
5388b2  mov edx, 0x6e3dce
5388b7  xor ecx, ecx
5388b9  mov eax, dword ptr [0x6fb57c]
5388be  call 0x5d4420  ; CMDConsole::setBoolVariable
5388c3  call 0x53a35c
5388c8  mov eax, ebx
5388ca  call 0x538604
5388cf  mov ecx, eax
5388d1  mov edx, 0x6e3de7
5388d6  mov eax, dword ptr [0x6fb57c]
5388db  call 0x5d43f0  ; CMDConsole::setVariable
5388e0  push 0
5388e2  push 0
5388e4  mov edx, 0x6e3dff
5388e9  mov cl, 1
5388eb  mov eax, dword ptr [0x6fb57c]
5388f0  call 0x5d4690  ; CMDConsole::evaluate
5388f5  mov eax, dword ptr [ebx + 0x58]
5388f8  mov ecx, 0x186c0
5388fd  xor edx, edx
5388ff  mov ebx, dword ptr [eax]
538901  call dword ptr [ebx + 0x25c]
538907  xor eax, eax
538909  jmp 0x539035
53890e  push 0
538910  lea ecx, [esp + 4]
538914  xor edx, edx
538916  xor eax, eax
538918  call 0x460cc4
53891d  mov edx, dword ptr [esp]
538920  mov ecx, dword ptr [0x6fb57c]
538926  push edx
538927  push 0x6e3e1e
53892c  push ecx
53892d  call 0x5d4734  ; CMDConsole::evaluatef
538932  add esp, 0xc
538935  push 0x6e3e32
53893a  mov eax, dword ptr [0x6fb57c]
53893f  push eax
538940  call 0x5d4734  ; CMDConsole::evaluatef
538945  add esp, 8
538948  mov eax, ebx
53894a  call 0x538520
53894f  mov eax, ebx
538951  call 0x53909c
538956  mov eax, ebx
538958  call 0x53942c
53895d  mov edx, 0x6e3e4a
538962  mov cl, 1
538964  mov eax, dword ptr [0x6fb57c]
538969  call 0x5d4504  ; CMDConsole::getBoolVariable
53896e  test al, al
538970  je 0x53897c
538972  call 0x55ac00
538977  jmp 0x539029
53897c  call 0x55ac80
538981  jmp 0x539029
538986  mov eax, dword ptr [ebx + 0x58]
538989  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53898e  mov edx, 0x1fc9d
538993  call 0x5ba768  ; SimGui::Control::findControlWithTag
538998  lea edx, [esp + 0x10]
53899c  call 0x5be88c  ; SimGui::TextEdit::getText
5389a1  lea eax, [esp + 0x10]
5389a5  push eax
5389a6  call 0x6ae17c
5389ab  pop ecx
5389ac  mov ecx, eax
5389ae  mov edx, 0x6e3e60
5389b3  mov eax, dword ptr [0x6fb57c]
5389b8  call 0x5d443c  ; CMDConsole::setIntVariable
5389bd  jmp 0x539029
5389c2  mov eax, dword ptr [ebx + 0x58]
5389c5  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5389ca  mov edx, 0x23162
5389cf  call 0x5ba768  ; SimGui::Control::findControlWithTag
5389d4  lea edx, [esp + 0x110]
5389db  call 0x5be88c  ; SimGui::TextEdit::getText
5389e0  lea eax, [esp + 0x110]
5389e7  push eax
5389e8  call 0x6ae17c
5389ed  pop ecx
5389ee  mov ecx, eax
5389f0  mov edx, 0x6e3e72
5389f5  mov eax, dword ptr [0x6fb57c]
5389fa  call 0x5d443c  ; CMDConsole::setIntVariable
5389ff  jmp 0x539029
538a04  mov edx, 0x23166
538a09  mov eax, ebx
538a0b  call 0x5384d0
538a10  jmp 0x539029
538a15  mov edx, 0x23157
538a1a  mov eax, ebx
538a1c  call 0x5384d0
538a21  jmp 0x539029
538a26  mov edx, 0x23158
538a2b  mov eax, ebx
538a2d  call 0x5384d0
538a32  jmp 0x539029
538a37  mov eax, ebx
538a39  call 0x53a294
538a3e  mov eax, 1
538a43  jmp 0x539035
538a48  mov eax, ebx
538a4a  call 0x539ec8
538a4f  mov eax, ebx
538a51  call 0x53a190
538a56  mov eax, 1
538a5b  jmp 0x539035
538a60  mov eax, ebx
538a62  call 0x53a208
538a67  mov eax, 1
538a6c  jmp 0x539035
538a71  mov eax, ebx
538a73  call 0x53a164
538a78  mov eax, 1
538a7d  jmp 0x539035
538a82  mov eax, ebx
538a84  call 0x5396f0
538a89  test al, al
538a8b  je 0x538b78
538a91  mov eax, ebx
538a93  call 0x53a6e4
538a98  mov eax, ebx
538a9a  call 0x539ddc
538a9f  call 0x53a35c
538aa4  mov ecx, 0x6e3e9f
538aa9  mov edx, 0x6e3e87
538aae  mov eax, dword ptr [0x6fb57c]
538ab3  call 0x5d43f0  ; CMDConsole::setVariable
538ab8  push 0
538aba  push 0
538abc  mov edx, 0x6e3ea0
538ac1  xor ecx, ecx
538ac3  mov eax, dword ptr [0x6fb57c]
538ac8  call 0x5d4690  ; CMDConsole::evaluate
538acd  push 0
538acf  push 0
538ad1  mov edx, 0x6e3edb
538ad6  xor ecx, ecx
538ad8  mov eax, dword ptr [0x6fb57c]
538add  call 0x5d4690  ; CMDConsole::evaluate
538ae2  push 0
538ae4  push 0
538ae6  mov edx, 0x6e3f1a
538aeb  xor ecx, ecx
538aed  mov eax, dword ptr [0x6fb57c]
538af2  call 0x5d4690  ; CMDConsole::evaluate
538af7  mov edx, 0x6e3f2e
538afc  mov ecx, 0x22ab1
538b01  mov eax, dword ptr [0x6fb57c]
538b06  call 0x5d443c  ; CMDConsole::setIntVariable
538b0b  mov eax, ebx
538b0d  call 0x538604
538b12  mov ecx, eax
538b14  mov edx, 0x6e3f40
538b19  mov eax, dword ptr [0x6fb57c]
538b1e  call 0x5d43f0  ; CMDConsole::setVariable
538b23  push 0
538b25  push 0
538b27  mov edx, 0x6e3f55
538b2c  mov cl, 1
538b2e  mov eax, dword ptr [0x6fb57c]
538b33  call 0x5d4690  ; CMDConsole::evaluate
538b38  push 0
538b3a  push 0
538b3c  mov edx, 0x6e3f86
538b41  xor ecx, ecx
538b43  mov eax, dword ptr [0x6fb57c]
538b48  call 0x5d4690  ; CMDConsole::evaluate
538b4d  mov edx, 0x6e3fad
538b52  mov eax, dword ptr [0x6fb57c]
538b57  call 0x5d44d8  ; CMDConsole::getVariable
538b5c  call 0x53a738
538b61  call 0x55acd4
538b66  mov eax, dword ptr [ebx + 0x58]
538b69  mov edx, ebx
538b6b  mov ecx, 0x186ad
538b70  mov ebx, dword ptr [eax]
538b72  call dword ptr [ebx + 0x25c]
538b78  mov eax, 1
538b7d  jmp 0x539035
538b82  mov eax, ebx
538b84  call 0x53a6e4
538b89  call 0x53a35c
538b8e  mov ecx, 0x6e3fd7
538b93  mov edx, 0x6e3fbf
538b98  mov eax, dword ptr [0x6fb57c]
538b9d  call 0x5d43f0  ; CMDConsole::setVariable
538ba2  push 0
538ba4  push 0
538ba6  mov edx, 0x6e3fd8
538bab  mov cl, 1
538bad  mov eax, dword ptr [0x6fb57c]
538bb2  call 0x5d4690  ; CMDConsole::evaluate
538bb7  push 0
538bb9  push 0
538bbb  mov edx, 0x6e3ff4
538bc0  xor ecx, ecx
538bc2  mov eax, dword ptr [0x6fb57c]
538bc7  call 0x5d4690  ; CMDConsole::evaluate
538bcc  push 0
538bce  push 0
538bd0  mov edx, 0x6e4006
538bd5  xor ecx, ecx
538bd7  mov eax, dword ptr [0x6fb57c]
538bdc  call 0x5d4690  ; CMDConsole::evaluate
538be1  push 0
538be3  push 0
538be5  mov edx, 0x6e4018
538bea  xor ecx, ecx
538bec  mov eax, dword ptr [0x6fb57c]
538bf1  call 0x5d4690  ; CMDConsole::evaluate
538bf6  mov eax, ebx
538bf8  call 0x538628
538bfd  mov edx, 0x6e4031
538c02  mov ecx, 0x22ab1
538c07  mov eax, dword ptr [0x6fb57c]
538c0c  call 0x5d443c  ; CMDConsole::setIntVariable
538c11  mov edx, 0x6e4043
538c16  mov eax, dword ptr [0x6fb57c]
538c1b  call 0x5d44d8  ; CMDConsole::getVariable
538c20  call 0x53a738
538c25  call 0x55acd4
538c2a  mov eax, dword ptr [ebx + 0x58]
538c2d  mov edx, ebx
538c2f  mov ecx, 0x186ad
538c34  mov ebx, dword ptr [eax]
538c36  call dword ptr [ebx + 0x25c]
538c3c  mov eax, 1
538c41  jmp 0x539035
538c46  mov edx, 0x6e4055
538c4b  mov cl, 1
538c4d  mov eax, dword ptr [0x6fb57c]
538c52  call 0x5d4420  ; CMDConsole::setBoolVariable
538c57  mov eax, 1
538c5c  jmp 0x539035
538c61  mov edx, 0x6e406d
538c66  xor ecx, ecx
538c68  mov eax, dword ptr [0x6fb57c]
538c6d  call 0x5d4420  ; CMDConsole::setBoolVariable
538c72  mov eax, 1
538c77  jmp 0x539035
538c7c  mov edx, 0x6e4085
538c81  mov cl, 1
538c83  mov eax, dword ptr [0x6fb57c]
538c88  call 0x5d4420  ; CMDConsole::setBoolVariable
538c8d  mov eax, 1
538c92  jmp 0x539035
538c97  mov edx, 0x6e4097
538c9c  xor ecx, ecx
538c9e  mov eax, dword ptr [0x6fb57c]
538ca3  call 0x5d4420  ; CMDConsole::setBoolVariable
538ca8  mov eax, 1
538cad  jmp 0x539035
538cb2  mov edx, 0x6e40a9
538cb7  mov cl, 1
538cb9  mov eax, dword ptr [0x6fb57c]
538cbe  call 0x5d4420  ; CMDConsole::setBoolVariable
538cc3  mov eax, 1
538cc8  jmp 0x539035
538ccd  mov edx, 0x6e40bd
538cd2  xor ecx, ecx
538cd4  mov eax, dword ptr [0x6fb57c]
538cd9  call 0x5d4420  ; CMDConsole::setBoolVariable
538cde  mov eax, 1
538ce3  jmp 0x539035
538ce8  mov edx, 0x6e40d1
538ced  mov cl, 1
538cef  mov eax, dword ptr [0x6fb57c]
538cf4  call 0x5d4420  ; CMDConsole::setBoolVariable
538cf9  mov eax, 1
538cfe  jmp 0x539035
538d03  mov edx, 0x6e40e7
538d08  xor ecx, ecx
538d0a  mov eax, dword ptr [0x6fb57c]
538d0f  call 0x5d4420  ; CMDConsole::setBoolVariable
538d14  mov eax, 1
538d19  jmp 0x539035
538d1e  mov edx, 0x6e40fd
538d23  mov cl, 1
538d25  mov eax, dword ptr [0x6fb57c]
538d2a  call 0x5d4420  ; CMDConsole::setBoolVariable
538d2f  mov eax, 1
538d34  jmp 0x539035
538d39  mov edx, 0x6e4119
538d3e  xor ecx, ecx
538d40  mov eax, dword ptr [0x6fb57c]
538d45  call 0x5d4420  ; CMDConsole::setBoolVariable
538d4a  mov eax, 1
538d4f  jmp 0x539035
538d54  mov edx, 0x6e4135
538d59  mov cl, 1
538d5b  mov eax, dword ptr [0x6fb57c]
538d60  call 0x5d4420  ; CMDConsole::setBoolVariable
538d65  mov eax, 1
538d6a  jmp 0x539035
538d6f  mov edx, 0x6e4146
538d74  xor ecx, ecx
538d76  mov eax, dword ptr [0x6fb57c]
538d7b  call 0x5d4420  ; CMDConsole::setBoolVariable
538d80  mov eax, 1
538d85  jmp 0x539035
538d8a  mov edx, 0x6e4157
538d8f  mov cl, 1
538d91  mov eax, dword ptr [0x6fb57c]
538d96  call 0x5d4504  ; CMDConsole::getBoolVariable
538d9b  test al, al
538d9d  mov edx, 0x6e416d
538da2  mov cl, 1
538da4  mov eax, dword ptr [0x6fb57c]
538da9  call 0x5d4420  ; CMDConsole::setBoolVariable
538dae  call 0x55ac00
538db3  mov eax, 1
538db8  jmp 0x539035
538dbd  mov edx, 0x6e4183
538dc2  xor ecx, ecx
538dc4  mov eax, dword ptr [0x6fb57c]
538dc9  call 0x5d4420  ; CMDConsole::setBoolVariable
538dce  call 0x55ac80
538dd3  mov eax, 1
538dd8  jmp 0x539035
538ddd  mov eax, dword ptr [ebx + 0x58]
538de0  call 0x5b44dc  ; SimGui::Canvas::getContentControl
538de5  mov edx, 0x2316a
538dea  call 0x5ba768  ; SimGui::Control::findControlWithTag
538def  call 0x4c3430
538df4  mov dword ptr [esp + 4], eax
538df8  mov ecx, dword ptr [esp + 4]
538dfc  test ecx, ecx
538dfe  je 0x539029
538e04  mov eax, dword ptr [ebx + 0x58]
538e07  call 0x5b44dc  ; SimGui::Canvas::getContentControl
538e0c  mov edx, 0x23170
538e11  call 0x5ba768  ; SimGui::Control::findControlWithTag
538e16  mov ebp, eax
538e18  mov eax, dword ptr [ebx + 0x58]
538e1b  call 0x5b44dc  ; SimGui::Canvas::getContentControl
538e20  mov edx, 0x23171
538e25  call 0x5ba768  ; SimGui::Control::findControlWithTag
538e2a  mov dword ptr [esp + 8], eax
538e2e  mov edx, 0x20017
538e33  mov eax, dword ptr [ebx + 0x44]
538e36  call 0x591348  ; SimTagDictionary::getString
538e3b  push eax
538e3c  mov ecx, dword ptr [esp + 8]
538e40  mov eax, dword ptr [ecx]
538e42  push eax
538e43  call 0x671af8
538e48  add esp, 8
538e4b  test eax, eax
538e4d  je 0x538e63
538e4f  mov byte ptr [ebp + 0x1b4], 1
538e56  mov edx, dword ptr [esp + 8]
538e5a  mov byte ptr [edx + 0x1b4], 1
538e61  jmp 0x538e75
538e63  mov byte ptr [ebp + 0x1b4], 0
538e6a  mov ecx, dword ptr [esp + 8]
538e6e  mov byte ptr [ecx + 0x1b4], 0
538e75  mov eax, ebp
538e77  call 0x5baf8c  ; SimGui::Control::setUpdate
538e7c  mov eax, dword ptr [esp + 8]
538e80  call 0x5baf8c  ; SimGui::Control::setUpdate
538e85  jmp 0x539029
538e8a  mov eax, dword ptr [ebx + 0x58]
538e8d  call 0x5b44dc  ; SimGui::Canvas::getContentControl
538e92  mov edx, 0x2316a
538e97  call 0x5ba768  ; SimGui::Control::findControlWithTag
538e9c  call 0x4c3430
538ea1  mov ebp, eax
538ea3  test ebp, ebp
538ea5  je 0x539029
538eab  mov ecx, dword ptr [ebp]
538eae  mov edx, 0x6e4199
538eb3  mov eax, dword ptr [0x6fb57c]
538eb8  call 0x5d43f0  ; CMDConsole::setVariable
538ebd  mov ecx, dword ptr [ebp + 4]
538ec0  mov edx, 0x6e41ad
538ec5  mov eax, dword ptr [0x6fb57c]
538eca  call 0x5d43f0  ; CMDConsole::setVariable
538ecf  mov edx, 0x6e41bf
538ed4  mov cl, 1
538ed6  mov eax, dword ptr [0x6fb57c]
538edb  call 0x5d4420  ; CMDConsole::setBoolVariable
538ee0  mov edx, 0x1add0
538ee5  mov eax, dword ptr [ebx + 0x44]
538ee8  call 0x591348  ; SimTagDictionary::getString
538eed  push eax
538eee  push 0x6e41d0
538ef3  lea ecx, [esp + 0x218]
538efa  push ecx
538efb  call 0x6aad50
538f00  add esp, 0xc
538f03  lea eax, [esp + 0x210]
538f0a  push eax
538f0b  mov edx, dword ptr [0x6fb57c]
538f11  push edx
538f12  call 0x5d4734  ; CMDConsole::evaluatef
538f17  add esp, 8
538f1a  jmp 0x539029
538f1f  mov eax, dword ptr [ebx + 0x58]
538f22  call 0x5b44dc  ; SimGui::Canvas::getContentControl
538f27  mov edx, 0x2316a
538f2c  call 0x5ba768  ; SimGui::Control::findControlWithTag
538f31  call 0x4c36a8
538f36  cmp eax, 0xb
538f39  jge 0x538fb0
538f3b  mov ecx, 0x6e4204
538f40  mov edx, 0x6e41f0
538f45  mov eax, dword ptr [0x6fb57c]
538f4a  call 0x5d43f0  ; CMDConsole::setVariable
538f4f  mov ecx, 0x6e4217
538f54  mov edx, 0x6e4205
538f59  mov eax, dword ptr [0x6fb57c]
538f5e  call 0x5d43f0  ; CMDConsole::setVariable
538f63  mov edx, 0x6e421c
538f68  xor ecx, ecx
538f6a  mov eax, dword ptr [0x6fb57c]
538f6f  call 0x5d4420  ; CMDConsole::setBoolVariable
538f74  mov edx, 0x1add0
538f79  mov eax, dword ptr [ebx + 0x44]
538f7c  call 0x591348  ; SimTagDictionary::getString
538f81  push eax
538f82  push 0x6e422d
538f87  lea ecx, [esp + 0x318]
538f8e  push ecx
538f8f  call 0x6aad50
538f94  add esp, 0xc
538f97  lea eax, [esp + 0x310]
538f9e  push eax
538f9f  mov edx, dword ptr [0x6fb57c]
538fa5  push edx
538fa6  call 0x5d4734  ; CMDConsole::evaluatef
538fab  add esp, 8
538fae  jmp 0x539029
538fb0  mov edx, 0x2003a
538fb5  mov eax, dword ptr [ebx + 0x44]
538fb8  call 0x591348  ; SimTagDictionary::getString
538fbd  mov ecx, eax
538fbf  mov edx, 0x6e424d
538fc4  mov eax, dword ptr [0x6fb57c]
538fc9  call 0x5d43f0  ; CMDConsole::setVariable
538fce  mov eax, dword ptr [ebx + 0x58]
538fd1  mov ecx, 0x1adb4
538fd6  mov edx, ebx
538fd8  mov ebp, dword ptr [eax]
538fda  call dword ptr [ebp + 0x25c]
538fe0  jmp 0x539029
538fe2  mov eax, dword ptr [ebx + 0x58]
538fe5  call 0x5b44dc  ; SimGui::Canvas::getContentControl
538fea  mov edx, 0x2316a
538fef  call 0x5ba768  ; SimGui::Control::findControlWithTag
538ff4  mov ebp, eax
538ff6  mov eax, ebp
538ff8  call 0x4c3450
538ffd  mov dword ptr [esp + 0xc], eax
539001  mov eax, ebp
539003  call 0x4c36b0
539008  mov edx, dword ptr [esp + 0xc]
53900c  mov eax, ebp
53900e  call 0x4c3458
539013  mov eax, ebp
539015  call 0x4c3450
53901a  inc eax
53901b  jne 0x539029
53901d  mov edx, dword ptr [esp + 0xc]
539021  mov eax, ebp
539023  dec edx
539024  call 0x4c3458
539029  lea eax, [ebx + 0x4c]
53902c  mov ecx, esi
53902e  mov edx, edi
539030  call 0x5b92c0  ; SimGui::Responder::onMessage
539035  add esp, 0x410
53903b  pop ebp
53903c  pop edi
53903d  pop esi
53903e  pop ebx
53903f  ret 
539040  push ebx
539041  mov ebx, eax
539043  test ecx, ecx
539045  je 0x539099
539047  mov eax, ecx
539049  call 0x5ba980  ; SimGui::Control::getTag
53904e  cmp eax, 0x1fc6b
539053  jne 0x539099
539055  mov eax, ebx
539057  call 0x5399a4
53905c  mov eax, ebx
53905e  call 0x539ec8
539063  mov eax, ebx
539065  call 0x539c88
53906a  mov eax, ebx
53906c  call 0x53a068
539071  mov eax, ebx
539073  call 0x53909c
539078  mov eax, ebx
53907a  call 0x53942c
53907f  mov eax, ebx
539081  call 0x539370
539086  mov edx, 0x23155
53908b  mov eax, ebx
53908d  call 0x53859c
539092  mov eax, ebx
539094  call 0x53a57c
539099  pop ebx
53909a  ret 
53909b  nop 
53909c  push ebx
53909d  push esi
53909e  push edi
53909f  mov esi, eax
5390a1  mov eax, dword ptr [esi + 0x58]
5390a4  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5390a9  mov edx, 0x1fc99
5390ae  call 0x5ba768  ; SimGui::Control::findControlWithTag
5390b3  mov edi, eax
5390b5  mov edx, 0x6e4259
5390ba  xor ecx, ecx
5390bc  mov eax, dword ptr [0x6fb57c]
5390c1  call 0x5d4504  ; CMDConsole::getBoolVariable
5390c6  mov ebx, eax
5390c8  mov edx, 0x6e4271
5390cd  mov byte ptr [edi + 0x2f0], bl
5390d3  mov ecx, ebx
5390d5  mov eax, dword ptr [0x6fb57c]
5390da  call 0x5d4420  ; CMDConsole::setBoolVariable
5390df  mov eax, dword ptr [esi + 0x58]
5390e2  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5390e7  mov edx, 0x1fc9b
5390ec  call 0x5ba768  ; SimGui::Control::findControlWithTag
5390f1  mov edi, eax
5390f3  mov edx, 0x6e4289
5390f8  xor ecx, ecx
5390fa  mov eax, dword ptr [0x6fb57c]
5390ff  call 0x5d4504  ; CMDConsole::getBoolVariable
539104  mov ebx, eax
539106  mov edx, 0x6e429b
53910b  mov byte ptr [edi + 0x2f0], bl
539111  mov ecx, ebx
539113  mov eax, dword ptr [0x6fb57c]
539118  call 0x5d4420  ; CMDConsole::setBoolVariable
53911d  mov eax, dword ptr [esi + 0x58]
539120  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539125  mov edx, 0x2316c
53912a  call 0x5ba768  ; SimGui::Control::findControlWithTag
53912f  mov edi, eax
539131  mov edx, 0x6e42ad
539136  mov cl, 1
539138  mov eax, dword ptr [0x6fb57c]
53913d  call 0x5d4504  ; CMDConsole::getBoolVariable
539142  mov ebx, eax
539144  mov edx, 0x6e42c1
539149  mov byte ptr [edi + 0x2f0], bl
53914f  mov ecx, ebx
539151  mov eax, dword ptr [0x6fb57c]
539156  call 0x5d4420  ; CMDConsole::setBoolVariable
53915b  mov eax, dword ptr [esi + 0x58]
53915e  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539163  mov edx, 0x2316e
539168  call 0x5ba768  ; SimGui::Control::findControlWithTag
53916d  mov edi, eax
53916f  mov edx, 0x6e42d5
539174  mov cl, 1
539176  mov eax, dword ptr [0x6fb57c]
53917b  call 0x5d4504  ; CMDConsole::getBoolVariable
539180  movsx ebx, al
539183  cmp ebx, 1
539186  mov edx, 0x6e42e3
53918b  sbb ebx, ebx
53918d  neg ebx
53918f  movsx ecx, bl
539192  cmp ecx, 1
539195  mov byte ptr [edi + 0x2f0], bl
53919b  sbb ecx, ecx
53919d  mov eax, dword ptr [0x6fb57c]
5391a2  neg ecx
5391a4  call 0x5d4420  ; CMDConsole::setBoolVariable
5391a9  mov eax, dword ptr [esi + 0x58]
5391ac  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5391b1  mov edx, 0x1fdc4
5391b6  call 0x5ba768  ; SimGui::Control::findControlWithTag
5391bb  mov edi, eax
5391bd  mov edx, 0x6e42f1
5391c2  xor ecx, ecx
5391c4  mov eax, dword ptr [0x6fb57c]
5391c9  call 0x5d4504  ; CMDConsole::getBoolVariable
5391ce  mov ebx, eax
5391d0  mov edx, 0x6e430d
5391d5  mov byte ptr [edi + 0x2f0], bl
5391db  mov ecx, ebx
5391dd  mov eax, dword ptr [0x6fb57c]
5391e2  call 0x5d4420  ; CMDConsole::setBoolVariable
5391e7  mov eax, dword ptr [esi + 0x58]
5391ea  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5391ef  mov edx, 0x1feea
5391f4  call 0x5ba768  ; SimGui::Control::findControlWithTag
5391f9  mov edi, eax
5391fb  mov edx, 0x6e4329
539200  mov cl, 1
539202  mov eax, dword ptr [0x6fb57c]
539207  call 0x5d4504  ; CMDConsole::getBoolVariable
53920c  mov ebx, eax
53920e  mov edx, 0x6e433a
539213  mov byte ptr [edi + 0x2f0], bl
539219  mov ecx, ebx
53921b  mov eax, dword ptr [0x6fb57c]
539220  call 0x5d4420  ; CMDConsole::setBoolVariable
539225  mov eax, dword ptr [esi + 0x58]
539228  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53922d  mov edx, 0x1ff2f
539232  call 0x5ba768  ; SimGui::Control::findControlWithTag
539237  mov edi, eax
539239  mov edx, 0x6e434b
53923e  mov cl, 1
539240  mov eax, dword ptr [0x6fb57c]
539245  call 0x5d4504  ; CMDConsole::getBoolVariable
53924a  mov ebx, eax
53924c  mov edx, 0x6e4361
539251  mov byte ptr [edi + 0x2f0], bl
539257  mov ecx, ebx
539259  mov eax, dword ptr [0x6fb57c]
53925e  call 0x5d4420  ; CMDConsole::setBoolVariable
539263  mov eax, dword ptr [esi + 0x58]
539266  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53926b  mov edx, 0x1fe54
539270  call 0x5ba768  ; SimGui::Control::findControlWithTag
539275  mov edi, eax
539277  mov edx, 0x6e4377
53927c  xor ecx, ecx
53927e  mov eax, dword ptr [0x6fb57c]
539283  call 0x5d4504  ; CMDConsole::getBoolVariable
539288  mov ebx, eax
53928a  mov edx, 0x6e438d
53928f  mov byte ptr [edi + 0x2f0], bl
539295  mov ecx, ebx
539297  mov eax, dword ptr [0x6fb57c]
53929c  call 0x5d4420  ; CMDConsole::setBoolVariable
5392a1  mov eax, dword ptr [esi + 0x58]
5392a4  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5392a9  mov edx, 0x1fed9
5392ae  call 0x5ba768  ; SimGui::Control::findControlWithTag
5392b3  mov edi, eax
5392b5  mov edx, 0x6e43a3
5392ba  xor ecx, ecx
5392bc  mov eax, dword ptr [0x6fb57c]
5392c1  call 0x5d4504  ; CMDConsole::getBoolVariable
5392c6  mov ebx, eax
5392c8  mov edx, 0x6e43b7
5392cd  mov byte ptr [edi + 0x2f0], bl
5392d3  mov ecx, ebx
5392d5  mov eax, dword ptr [0x6fb57c]
5392da  call 0x5d4420  ; CMDConsole::setBoolVariable
5392df  mov eax, dword ptr [esi + 0x58]
5392e2  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5392e7  mov edx, 0x2316c
5392ec  call 0x5ba768  ; SimGui::Control::findControlWithTag
5392f1  mov edi, eax
5392f3  mov edx, 0x6e43cb
5392f8  xor ecx, ecx
5392fa  mov eax, dword ptr [0x6fb57c]
5392ff  call 0x5d4504  ; CMDConsole::getBoolVariable
539304  mov ebx, eax
539306  mov edx, 0x6e43df
53930b  mov byte ptr [edi + 0x2f0], bl
539311  mov ecx, ebx
539313  mov eax, dword ptr [0x6fb57c]
539318  call 0x5d4420  ; CMDConsole::setBoolVariable
53931d  mov eax, dword ptr [esi + 0x58]
539320  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539325  mov edx, 0x2316e
53932a  call 0x5ba768  ; SimGui::Control::findControlWithTag
53932f  mov edi, eax
539331  mov edx, 0x6e43f3
539336  xor ecx, ecx
539338  mov eax, dword ptr [0x6fb57c]
53933d  call 0x5d4504  ; CMDConsole::getBoolVariable
539342  movsx ebx, al
539345  cmp ebx, 1
539348  mov edx, 0x6e4401
53934d  sbb ebx, ebx
53934f  neg ebx
539351  movsx ecx, bl
539354  cmp ecx, 1
539357  mov byte ptr [edi + 0x2f0], bl
53935d  sbb ecx, ecx
53935f  mov eax, dword ptr [0x6fb57c]
539364  neg ecx
539366  call 0x5d4420  ; CMDConsole::setBoolVariable
53936b  pop edi
53936c  pop esi
53936d  pop ebx
53936e  ret 
53936f  nop 
539370  push ebx
539371  mov ebx, eax
539373  push esi
539374  push edi
539375  add esp, 0xfffffec0
53937b  mov eax, dword ptr [ebx + 0x58]
53937e  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539383  mov edx, 0x2315d
539388  call 0x5ba768  ; SimGui::Control::findControlWithTag
53938d  mov esi, eax
53938f  mov eax, esi
539391  call 0x4dd3a8
539396  mov ebx, eax
539398  push esp
539399  push 0x6e440f
53939e  call 0x6b30ac
5393a3  mov edi, eax
5393a5  cmp edi, -1
5393a8  je 0x5393ca
5393aa  movsx eax, byte ptr [esp + 0x2c]
5393af  cmp eax, 0x5f
5393b2  je 0x5393bf
5393b4  lea edx, [esp + 0x2c]
5393b8  mov eax, ebx
5393ba  call 0x4e36b0
5393bf  push esp
5393c0  push edi
5393c1  call 0x6b30b2
5393c6  test eax, eax
5393c8  jne 0x5393aa
5393ca  mov edx, 0x6e441c
5393cf  mov eax, dword ptr [0x6fb57c]
5393d4  call 0x5d44d8  ; CMDConsole::getVariable
5393d9  test eax, eax
5393db  je 0x5393e3
5393dd  mov dl, byte ptr [eax]
5393df  test dl, dl
5393e1  jne 0x5393f2
5393e3  mov edx, 0x6e4434
5393e8  mov eax, dword ptr [0x6fb57c]
5393ed  call 0x5d44d8  ; CMDConsole::getVariable
5393f2  test eax, eax
5393f4  je 0x539400
5393f6  mov cl, byte ptr [eax]
5393f8  test cl, cl
5393fa  je 0x539400
5393fc  mov edx, eax
5393fe  jmp 0x539405
539400  mov edx, 0x6e4449
539405  mov eax, ebx
539407  call 0x4e3280
53940c  test eax, eax
53940e  jge 0x539412
539410  xor eax, eax
539412  mov edx, eax
539414  mov eax, ebx
539416  call 0x4e3838
53941b  mov eax, esi
53941d  call 0x4dd3b8
539422  add esp, 0x140
539428  pop edi
539429  pop esi
53942a  pop ebx
53942b  ret 
53942c  push ebx
53942d  push esi
53942e  mov esi, eax
539430  push edi
539431  push ebp
539432  add esp, 0xffffff00
539438  mov eax, dword ptr [esi + 0x58]
53943b  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539440  mov edx, 0x1fc9d
539445  call 0x5ba768  ; SimGui::Control::findControlWithTag
53944a  mov ebx, eax
53944c  mov edx, 0x6e445b
539451  mov ecx, 0xa
539456  mov dword ptr [ebx + 0x454], 0x1fc9d
539460  mov eax, dword ptr [0x6fb57c]
539465  call 0x5d4528  ; CMDConsole::getIntVariable
53946a  cmp eax, 4
53946d  jge 0x539474
53946f  mov eax, 4
539474  cmp eax, 0xf
539477  jle 0x53947e
539479  mov eax, 0xf
53947e  push eax
53947f  push 0x6e446d
539484  lea edx, [esp + 8]
539488  push edx
539489  call 0x6aad50
53948e  mov eax, ebx
539490  add esp, 0xc
539493  mov edx, esp
539495  mov ecx, dword ptr [eax]
539497  call dword ptr [ecx + 0x104]
53949d  mov eax, dword ptr [esi + 0x58]
5394a0  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5394a5  mov edx, 0x23162
5394aa  call 0x5ba768  ; SimGui::Control::findControlWithTag
5394af  mov ebx, eax
5394b1  mov edx, 0x6e4470
5394b6  xor ecx, ecx
5394b8  mov dword ptr [ebx + 0x454], 0x23162
5394c2  mov eax, dword ptr [0x6fb57c]
5394c7  call 0x5d4528  ; CMDConsole::getIntVariable
5394cc  test eax, eax
5394ce  jge 0x5394d2
5394d0  xor eax, eax
5394d2  test eax, eax
5394d4  je 0x5394f7
5394d6  push eax
5394d7  push 0x6e4485
5394dc  lea edx, [esp + 8]
5394e0  push edx
5394e1  call 0x6aad50
5394e6  mov eax, ebx
5394e8  add esp, 0xc
5394eb  mov edx, esp
5394ed  mov ecx, dword ptr [eax]
5394ef  call dword ptr [ecx + 0x104]
5394f5  jmp 0x539506
5394f7  mov edx, 0x6e4488
5394fc  mov eax, ebx
5394fe  mov ecx, dword ptr [eax]
539500  call dword ptr [ecx + 0x104]
539506  mov eax, dword ptr [esi + 0x58]
539509  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53950e  mov edx, 0x23168
539513  call 0x5ba768  ; SimGui::Control::findControlWithTag
539518  mov ebx, eax
53951a  mov edx, 0x6e4489
53951f  mov eax, dword ptr [0x6fb57c]
539524  call 0x5d44d8  ; CMDConsole::getVariable
539529  mov edx, eax
53952b  mov eax, ebx
53952d  mov ecx, dword ptr [eax]
53952f  call dword ptr [ecx + 0x104]
539535  mov dword ptr [ebx + 0x454], 0x23168
53953f  mov eax, dword ptr [esi + 0x58]
539542  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539547  mov edx, 0x23169
53954c  call 0x5ba768  ; SimGui::Control::findControlWithTag
539551  mov ebx, eax
539553  mov edx, 0x6e4498
539558  mov eax, dword ptr [0x6fb57c]
53955d  call 0x5d44d8  ; CMDConsole::getVariable
539562  mov edx, eax
539564  mov eax, ebx
539566  mov ecx, dword ptr [eax]
539568  call dword ptr [ecx + 0x104]
53956e  mov dword ptr [ebx + 0x454], 0x23169
539578  mov edx, 0x6e44a7
53957d  xor ecx, ecx
53957f  mov eax, dword ptr [0x6fb57c]
539584  call 0x5d4504  ; CMDConsole::getBoolVariable
539589  test al, al
53958b  jne 0x5396e5
539591  mov eax, dword ptr [esi + 0x58]
539594  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539599  mov edx, 0x2316a
53959e  call 0x5ba768  ; SimGui::Control::findControlWithTag
5395a3  mov edi, eax
5395a5  mov eax, edi
5395a7  call 0x4c31a8
5395ac  mov eax, dword ptr [esi + 0x44]
5395af  mov edx, 0x20018
5395b4  call 0x591348  ; SimTagDictionary::getString
5395b9  push eax
5395ba  mov edx, 0x20017
5395bf  mov eax, dword ptr [esi + 0x44]
5395c2  call 0x591348  ; SimTagDictionary::getString
5395c7  mov edx, eax
5395c9  mov eax, edi
5395cb  pop ecx
5395cc  call 0x4c32a8
5395d1  mov ebx, 1
5395d6  push ebx
5395d7  push 0x6e44ba
5395dc  lea eax, [esp + 8]
5395e0  push eax
5395e1  call 0x6aad50
5395e6  add esp, 0xc
5395e9  mov eax, dword ptr [0x6fb57c]
5395ee  mov edx, esp
5395f0  call 0x5d44d8  ; CMDConsole::getVariable
5395f5  mov ebp, eax
5395f7  push ebx
5395f8  push 0x6e44c9
5395fd  lea eax, [esp + 8]
539601  push eax
539602  call 0x6aad50
539607  add esp, 0xc
53960a  mov eax, dword ptr [0x6fb57c]
53960f  mov edx, esp
539611  call 0x5d44d8  ; CMDConsole::getVariable
539616  test ebp, ebp
539618  je 0x53962c
53961a  mov dl, byte ptr [ebp]
53961d  test dl, dl
53961f  je 0x53962c
539621  mov ecx, eax
539623  mov edx, ebp
539625  mov eax, edi
539627  call 0x4c32a8
53962c  inc ebx
53962d  cmp ebx, 0xa
539630  jl 0x5395d6
539632  mov edx, 0x6e44d6
539637  mov eax, dword ptr [0x6fb57c]
53963c  call 0x5d44d8  ; CMDConsole::getVariable
539641  push eax
539642  call 0x6a6894
539647  pop ecx
539648  test eax, eax
53964a  jne 0x539667
53964c  mov eax, 0x20017
539651  call 0x591378  ; SimTagDictionary::getString
539656  mov ecx, eax
539658  mov edx, 0x6e44e3
53965d  mov eax, dword ptr [0x6fb57c]
539662  call 0x5d43f0  ; CMDConsole::setVariable
539667  mov edx, 0x6e44f0
53966c  mov eax, dword ptr [0x6fb57c]
539671  call 0x5d44d8  ; CMDConsole::getVariable
539676  mov edx, eax
539678  mov eax, edi
53967a  call 0x4c33e8
53967f  mov eax, dword ptr [esi + 0x44]
539682  mov edx, 0x20017
539687  call 0x591348  ; SimTagDictionary::getString
53968c  push eax
53968d  mov edx, 0x6e44fd
539692  mov eax, dword ptr [0x6fb57c]
539697  call 0x5d44d8  ; CMDConsole::getVariable
53969c  push eax
53969d  call 0x671af8
5396a2  add esp, 8
5396a5  test eax, eax
5396a7  jne 0x5396e5
5396a9  mov eax, dword ptr [esi + 0x58]
5396ac  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5396b1  mov edx, 0x23170
5396b6  call 0x5ba768  ; SimGui::Control::findControlWithTag
5396bb  mov byte ptr [eax + 0x1b4], 0
5396c2  call 0x5baf8c  ; SimGui::Control::setUpdate
5396c7  mov eax, dword ptr [esi + 0x58]
5396ca  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5396cf  mov edx, 0x23171
5396d4  call 0x5ba768  ; SimGui::Control::findControlWithTag
5396d9  mov byte ptr [eax + 0x1b4], 0
5396e0  call 0x5baf8c  ; SimGui::Control::setUpdate
5396e5  add esp, 0x100
5396eb  pop ebp
5396ec  pop edi
5396ed  pop esi
5396ee  pop ebx
5396ef  ret 
5396f0  push ebx
5396f1  mov ebx, eax
5396f3  push esi
5396f4  push edi
5396f5  push ebp
5396f6  add esp, 0xffffff00
5396fc  mov eax, dword ptr [ebx + 0x58]
5396ff  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539704  mov edx, 0x1fc9d
539709  call 0x5ba768  ; SimGui::Control::findControlWithTag
53970e  mov edx, esp
539710  call 0x5be88c  ; SimGui::TextEdit::getText
539715  push esp
539716  call 0x6ae17c
53971b  pop ecx
53971c  cmp eax, 4
53971f  jl 0x539726
539721  cmp eax, 0xf
539724  jle 0x53975a
539726  mov eax, 0x1fe80
53972b  call 0x591378  ; SimTagDictionary::getString
539730  mov ecx, eax
539732  mov edx, 0x6e450a
539737  mov eax, dword ptr [0x6fb57c]
53973c  call 0x5d43f0  ; CMDConsole::setVariable
539741  mov eax, dword ptr [ebx + 0x58]
539744  mov edx, ebx
539746  mov ecx, 0x1adb4
53974b  mov ebx, dword ptr [eax]
53974d  call dword ptr [ebx + 0x25c]
539753  xor eax, eax
539755  jmp 0x539996
53975a  mov edx, 0x6e4515
53975f  mov ecx, eax
539761  mov eax, dword ptr [0x6fb57c]
539766  call 0x5d443c  ; CMDConsole::setIntVariable
53976b  mov eax, dword ptr [ebx + 0x58]
53976e  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539773  mov edx, 0x23162
539778  call 0x5ba768  ; SimGui::Control::findControlWithTag
53977d  mov edx, esp
53977f  call 0x5be88c  ; SimGui::TextEdit::getText
539784  push esp
539785  call 0x6ae17c
53978a  pop ecx
53978b  test eax, eax
53978d  jge 0x5397c3
53978f  mov eax, 0x1fe81
539794  call 0x591378  ; SimTagDictionary::getString
539799  mov ecx, eax
53979b  mov edx, 0x6e4527
5397a0  mov eax, dword ptr [0x6fb57c]
5397a5  call 0x5d43f0  ; CMDConsole::setVariable
5397aa  mov eax, dword ptr [ebx + 0x58]
5397ad  mov edx, ebx
5397af  mov ecx, 0x1adb4
5397b4  mov ebx, dword ptr [eax]
5397b6  call dword ptr [ebx + 0x25c]
5397bc  xor eax, eax
5397be  jmp 0x539996
5397c3  mov edx, 0x6e4532
5397c8  mov ecx, eax
5397ca  mov eax, dword ptr [0x6fb57c]
5397cf  call 0x5d443c  ; CMDConsole::setIntVariable
5397d4  mov eax, dword ptr [ebx + 0x58]
5397d7  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5397dc  mov edx, 0x23168
5397e1  call 0x5ba768  ; SimGui::Control::findControlWithTag
5397e6  mov edx, esp
5397e8  call 0x5be88c  ; SimGui::TextEdit::getText
5397ed  push esp
5397ee  call 0x6a6894
5397f3  pop ecx
5397f4  test eax, eax
5397f6  je 0x539809
5397f8  mov ecx, esp
5397fa  mov edx, 0x6e4547
5397ff  mov eax, dword ptr [0x6fb57c]
539804  call 0x5d43f0  ; CMDConsole::setVariable
539809  mov eax, dword ptr [ebx + 0x58]
53980c  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539811  mov edx, 0x23169
539816  call 0x5ba768  ; SimGui::Control::findControlWithTag
53981b  mov edx, esp
53981d  call 0x5be88c  ; SimGui::TextEdit::getText
539822  push esp
539823  call 0x6a6894
539828  pop ecx
539829  test eax, eax
53982b  je 0x53983e
53982d  mov ecx, esp
53982f  mov edx, 0x6e4556
539834  mov eax, dword ptr [0x6fb57c]
539839  call 0x5d43f0  ; CMDConsole::setVariable
53983e  mov esi, dword ptr [ebx + 0x44]
539841  mov edx, 0x2e
539846  mov eax, esi
539848  mov ecx, dword ptr [eax]
53984a  call dword ptr [ecx + 0x68]
53984d  mov ebp, eax
53984f  mov edx, 0x6e4565
539854  xor ecx, ecx
539856  mov eax, dword ptr [0x6fb57c]
53985b  call 0x5d4504  ; CMDConsole::getBoolVariable
539860  test al, al
539862  jne 0x539994
539868  mov eax, dword ptr [ebx + 0x58]
53986b  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539870  mov edx, 0x2316a
539875  call 0x5ba768  ; SimGui::Control::findControlWithTag
53987a  mov edi, eax
53987c  mov eax, edi
53987e  call 0x4c3430
539883  mov esi, eax
539885  test eax, eax
539887  je 0x539960
53988d  mov edx, dword ptr [esi]
53988f  push edx
539890  mov edx, 0x6e4578
539895  mov eax, dword ptr [0x6fb57c]
53989a  call 0x5d44d8  ; CMDConsole::getVariable
53989f  push eax
5398a0  call 0x671af8
5398a5  add esp, 8
5398a8  test eax, eax
5398aa  jne 0x5398cd
5398ac  mov edx, 0x6e4585
5398b1  xor ecx, ecx
5398b3  mov eax, dword ptr [0x6fb57c]
5398b8  call 0x5d4528  ; CMDConsole::getIntVariable
5398bd  push eax
5398be  mov ebx, dword ptr [esi + 4]
5398c1  push ebx
5398c2  call 0x6ae17c
5398c7  pop ecx
5398c8  pop edx
5398c9  cmp edx, eax
5398cb  je 0x539900
5398cd  mov eax, ebp
5398cf  call 0x66510c  ; IRCClient::disconnect
5398d4  mov ecx, dword ptr [esi]
5398d6  mov edx, 0x6e4596
5398db  mov eax, dword ptr [0x6fb57c]
5398e0  call 0x5d43f0  ; CMDConsole::setVariable
5398e5  mov ebx, dword ptr [esi + 4]
5398e8  push ebx
5398e9  call 0x6ae17c
5398ee  pop ecx
5398ef  mov ecx, eax
5398f1  mov edx, 0x6e45a3
5398f6  mov eax, dword ptr [0x6fb57c]
5398fb  call 0x5d443c  ; CMDConsole::setIntVariable
539900  mov ebx, 1
539905  lea edx, [ebx - 1]
539908  mov eax, edi
53990a  call 0x4c347c
53990f  mov esi, eax
539911  test eax, eax
539913  je 0x539958
539915  push ebx
539916  push 0x6e45b4
53991b  lea edx, [esp + 8]
53991f  push edx
539920  call 0x6aad50
539925  add esp, 0xc
539928  mov ecx, dword ptr [esi]
53992a  mov edx, esp
53992c  mov eax, dword ptr [0x6fb57c]
539931  call 0x5d43f0  ; CMDConsole::setVariable
539936  push ebx
539937  push 0x6e45c3
53993c  lea ecx, [esp + 8]
539940  push ecx
539941  call 0x6aad50
539946  add esp, 0xc
539949  mov ecx, dword ptr [esi + 4]
53994c  mov edx, esp
53994e  mov eax, dword ptr [0x6fb57c]
539953  call 0x5d43f0  ; CMDConsole::setVariable
539958  inc ebx
539959  cmp ebx, 0xa
53995c  jl 0x539905
53995e  jmp 0x539994
539960  mov edx, 0x1feb7
539965  mov eax, dword ptr [ebx + 0x44]
539968  call 0x591348  ; SimTagDictionary::getString
53996d  mov ecx, eax
53996f  mov edx, 0x6e45d0
539974  mov eax, dword ptr [0x6fb57c]
539979  call 0x5d43f0  ; CMDConsole::setVariable
53997e  mov eax, dword ptr [ebx + 0x58]
539981  mov edx, ebx
539983  mov ecx, 0x1adb4
539988  mov ebx, dword ptr [eax]
53998a  call dword ptr [ebx + 0x25c]
539990  xor eax, eax
539992  jmp 0x539996
539994  mov al, 1
539996  add esp, 0x100
53999c  pop ebp
53999d  pop edi
53999e  pop esi
53999f  pop ebx
5399a0  ret 
5399a1  nop 
5399a2  nop 
5399a3  nop 
5399a4  push ebx
5399a5  push esi
5399a6  push edi
5399a7  mov edi, eax
5399a9  push ebp
5399aa  add esp, -0x20
5399ad  mov eax, dword ptr [edi + 0x58]
5399b0  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5399b5  mov edx, 0x1fc7d
5399ba  call 0x5ba768  ; SimGui::Control::findControlWithTag
5399bf  mov dword ptr [esp], eax
5399c2  mov eax, dword ptr [esp]
5399c5  call 0x4dd3a8
5399ca  mov dword ptr [esp + 4], eax
5399ce  mov eax, dword ptr [edi + 0x58]
5399d1  call 0x5b44dc  ; SimGui::Canvas::getContentControl
5399d6  mov edx, 0x1fc7e
5399db  call 0x5ba768  ; SimGui::Control::findControlWithTag
5399e0  mov dword ptr [esp + 8], eax
5399e4  mov eax, dword ptr [esp + 8]
5399e8  call 0x4dd3a8
5399ed  mov dword ptr [esp + 0xc], eax
5399f1  mov edx, 0x6e45db
5399f6  mov eax, dword ptr [edi + 0x44]
5399f9  mov ecx, dword ptr [eax]
5399fb  call dword ptr [ecx + 0x6c]
5399fe  mov ebx, eax
539a00  push 0
539a02  push 0x47aecc
539a07  push 0x40246c
539a0c  test ebx, ebx
539a0e  je 0x539a14
539a10  mov edx, dword ptr [ebx]
539a12  jmp 0x539a16
539a14  xor edx, edx
539a16  push edx
539a17  push ebx
539a18  call 0x6a9464
539a1d  add esp, 0x14
539a20  mov esi, eax
539a22  mov ebx, dword ptr [esi + 0x140]
539a28  mov ebp, dword ptr [esi + 0x13c]
539a2e  test ebx, ebx
539a30  je 0x539a3b
539a32  mov eax, ebx
539a34  mov edx, dword ptr [eax]
539a36  call dword ptr [edx + 0x3c]
539a39  jmp 0x539a3d
539a3b  xor eax, eax
539a3d  mov dword ptr [esp + 0x10], eax
539a41  test ebp, ebp
539a43  je 0x539a4e
539a45  mov eax, ebp
539a47  mov edx, dword ptr [eax]
539a49  call dword ptr [edx + 0x3c]
539a4c  jmp 0x539a50
539a4e  xor eax, eax
539a50  mov dword ptr [esp + 0x14], eax
539a54  lea ecx, [esp + 0x18]
539a58  lea edx, [esp + 0x1c]
539a5c  mov eax, 0x757818
539a61  call 0x569bb8  ; GWDeviceManager::enumerateDevices
539a66  xor ebx, ebx
539a68  mov eax, dword ptr [esp + 0x1c]
539a6c  cmp ebx, eax
539a6e  jge 0x539b9f
539a74  mov edx, ebx
539a76  add edx, edx
539a78  lea edx, [edx + edx*2]
539a7b  mov ecx, dword ptr [esp + 0x18]
539a7f  mov eax, dword ptr [ecx + edx*8 + 4]
539a83  sub eax, 2
539a86  jb 0x539af9
539a88  sub eax, 3
539a8b  jne 0x539b92
539a91  mov edx, ebx
539a93  add edx, edx
539a95  lea edx, [edx + edx*2]
539a98  mov ecx, dword ptr [esp + 0x18]
539a9c  mov eax, dword ptr [ecx + edx*8 + 0x14]
539aa0  test eax, eax
539aa2  je 0x539ac5
539aa4  push 0x6e45e5
539aa9  mov edx, ebx
539aab  add edx, edx
539aad  lea edx, [edx + edx*2]
539ab0  mov ecx, dword ptr [esp + 0x1c]
539ab4  push eax
539ab5  call 0x671af8
539aba  add esp, 8
539abd  test eax, eax
539abf  je 0x539b92
539ac5  mov eax, ebx
539ac7  add eax, eax
539ac9  lea eax, [eax + eax*2]
539acc  mov edx, dword ptr [esp + 0x18]
539ad0  mov eax, dword ptr [edx + eax*8 + 0x14]
539ad4  test eax, eax
539ad6  je 0x539af9
539ad8  push 0x6e45f1
539add  mov edx, ebx
539adf  add edx, edx
539ae1  lea edx, [edx + edx*2]
539ae4  mov ecx, dword ptr [esp + 0x1c]
539ae8  push eax
539ae9  call 0x671af8
539aee  add esp, 8
539af1  test eax, eax
539af3  je 0x539b92
539af9  mov ebp, ebx
539afb  add ebp, ebp
539afd  lea ebp, [ebp + ebp*2]
539b01  mov eax, dword ptr [esp + 0x18]
539b05  test byte ptr [eax + ebp*8], 1
539b09  je 0x539b4a
539b0b  mov edx, dword ptr [esp + 0x18]
539b0f  mov eax, dword ptr [esp + 0xc]
539b13  mov edx, dword ptr [edx + ebp*8 + 0x10]
539b17  call 0x4e36b0
539b1c  mov ecx, dword ptr [esp + 0x18]
539b20  mov eax, dword ptr [ecx + ebp*8 + 4]
539b24  mov edx, dword ptr [esp + 0x14]
539b28  cmp eax, edx
539b2a  jne 0x539b4a
539b2c  mov eax, dword ptr [esp + 0xc]
539b30  call 0x4e3504
539b35  mov edx, eax
539b37  mov eax, dword ptr [esp + 0xc]
539b3b  dec edx
539b3c  call 0x4e3838
539b41  mov eax, dword ptr [esp + 8]
539b45  call 0x4dd3b8
539b4a  mov edx, dword ptr [esp + 0x18]
539b4e  test byte ptr [edx + ebp*8], 2
539b52  je 0x539b92
539b54  mov ecx, dword ptr [esp + 0x18]
539b58  mov eax, dword ptr [esp + 4]
539b5c  mov edx, dword ptr [ecx + ebp*8 + 0x10]
539b60  call 0x4e36b0
539b65  mov ecx, dword ptr [esp + 0x18]
539b69  mov eax, dword ptr [ecx + ebp*8 + 4]
539b6d  mov edx, dword ptr [esp + 0x10]
539b71  cmp eax, edx
539b73  jne 0x539b92
539b75  mov eax, dword ptr [esp + 4]
539b79  call 0x4e3504
539b7e  mov edx, eax
539b80  mov eax, dword ptr [esp + 4]
539b84  dec edx
539b85  call 0x4e3838
539b8a  mov eax, dword ptr [esp]
539b8d  call 0x4dd3b8
539b92  inc ebx
539b93  mov edx, dword ptr [esp + 0x1c]
539b97  cmp ebx, edx
539b99  jl 0x539a74
539b9f  mov ecx, dword ptr [esi + 0x144]
539ba5  test ecx, ecx
539ba7  je 0x539bbf
539ba9  mov eax, dword ptr [esi + 0x144]
539baf  mov edx, dword ptr [esi + 0x13c]
539bb5  cmp eax, edx
539bb7  sete cl
539bba  and ecx, 1
539bbd  jmp 0x539bc1
539bbf  xor ecx, ecx
539bc1  test cl, cl
539bc3  je 0x539bd4
539bc5  mov edx, dword ptr [esp + 0x14]
539bc9  mov eax, esi
539bcb  call 0x568cec  ; GWCanvas::getDeviceName
539bd0  mov edx, eax
539bd2  jmp 0x539be5
539bd4  mov edx, 0x6e45f6
539bd9  mov eax, dword ptr [0x6fb57c]
539bde  call 0x5d44d8  ; CMDConsole::getVariable
539be3  mov edx, eax
539be5  xor eax, eax
539be7  test edx, edx
539be9  je 0x539bfa
539beb  mov cl, byte ptr [edx]
539bed  test cl, cl
539bef  je 0x539bfa
539bf1  mov eax, dword ptr [esp + 0xc]
539bf5  call 0x4e3280
539bfa  cmp eax, -1
539bfd  jge 0x539c01
539bff  xor eax, eax
539c01  mov edx, eax
539c03  mov eax, dword ptr [esp + 0xc]
539c07  call 0x4e3838
539c0c  mov eax, dword ptr [esp + 8]
539c10  call 0x4dd3b8
539c15  mov eax, dword ptr [esp + 0xc]
539c19  call 0x4e388c
539c1e  mov ecx, eax
539c20  mov edx, 0x6e4610
539c25  mov eax, dword ptr [0x6fb57c]
539c2a  call 0x5d43f0  ; CMDConsole::setVariable
539c2f  mov eax, edi
539c31  call 0x53a190
539c36  mov edx, 0x6e462a
539c3b  mov eax, dword ptr [0x6fb57c]
539c40  call 0x5d44d8  ; CMDConsole::getVariable
539c45  mov edx, eax
539c47  xor eax, eax
539c49  test edx, edx
539c4b  je 0x539c5c
539c4d  mov cl, byte ptr [edx]
539c4f  test cl, cl
539c51  je 0x539c5c
539c53  mov eax, dword ptr [esp + 4]
539c57  call 0x4e3280
539c5c  cmp eax, -1
539c5f  jge 0x539c63
539c61  xor eax, eax
539c63  mov edx, eax
539c65  mov eax, dword ptr [esp + 4]
539c69  call 0x4e3838
539c6e  mov eax, dword ptr [esp]
539c71  call 0x4dd3b8
539c76  mov eax, edi
539c78  call 0x53a294
539c7d  add esp, 0x20
539c80  pop ebp
539c81  pop edi
539c82  pop esi
539c83  pop ebx
539c84  ret 
539c85  nop 
539c86  nop 
539c87  nop 
539c88  push ebx
539c89  push esi
539c8a  mov esi, eax
539c8c  push edi
539c8d  push ebp
539c8e  add esp, -0x10
539c91  mov eax, dword ptr [esi + 0x58]
539c94  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539c99  mov edx, 0x1fd8c
539c9e  call 0x5ba768  ; SimGui::Control::findControlWithTag
539ca3  mov dword ptr [esp], eax
539ca6  mov eax, dword ptr [esp]
539ca9  call 0x4dd3a8
539cae  mov ebx, eax
539cb0  mov edx, 0x1fc21
539cb5  mov eax, dword ptr [esi + 0x44]
539cb8  call 0x591348  ; SimTagDictionary::getString
539cbd  mov edx, eax
539cbf  mov eax, ebx
539cc1  call 0x4e36b0
539cc6  mov edi, dword ptr [esi + 0x44]
539cc9  mov edx, 0x15
539cce  mov eax, edi
539cd0  mov ecx, dword ptr [eax]
539cd2  call dword ptr [ecx + 0x68]
539cd5  mov dword ptr [esp + 4], eax
539cd9  mov byte ptr [esp + 8], 0
539cde  mov eax, dword ptr [esp + 4]
539ce2  test eax, eax
539ce4  je 0x539d5d
539ce6  mov edx, dword ptr [0x6f52d4]
539cec  test edx, edx
539cee  setne cl
539cf1  and ecx, 1
539cf4  mov byte ptr [esp + 8], cl
539cf8  mov al, byte ptr [esp + 8]
539cfc  test al, al
539cfe  jne 0x539d09
539d00  mov eax, dword ptr [esp + 4]
539d04  call 0x5ae470  ; Manager::open
539d09  mov dword ptr [esp + 0xc], 0x6e3d4c
539d11  xor ebp, ebp
539d13  mov edi, 0x6e3d3c
539d18  mov edx, dword ptr [edi]
539d1a  mov eax, dword ptr [esp + 4]
539d1e  call 0x5ae134  ; Manager::query
539d23  test al, al
539d25  je 0x539d3e
539d27  mov ecx, dword ptr [esp + 0xc]
539d2b  mov eax, dword ptr [esi + 0x44]
539d2e  mov edx, dword ptr [ecx]
539d30  call 0x591348  ; SimTagDictionary::getString
539d35  mov edx, eax
539d37  mov eax, ebx
539d39  call 0x4e36b0
539d3e  add dword ptr [esp + 0xc], 4
539d43  inc ebp
539d44  add edi, 4
539d47  cmp ebp, 4
539d4a  jl 0x539d18
539d4c  mov cl, byte ptr [esp + 8]
539d50  test cl, cl
539d52  jne 0x539d5d
539d54  mov eax, dword ptr [esp + 4]
539d58  call 0x5ae630
539d5d  mov edx, 0x6e464a
539d62  mov eax, dword ptr [0x6fb57c]
539d67  call 0x5d44d8  ; CMDConsole::getVariable
539d6c  mov edx, eax
539d6e  xor eax, eax
539d70  test edx, edx
539d72  je 0x539d83
539d74  mov cl, byte ptr [edx]
539d76  test cl, cl
539d78  je 0x539d83
539d7a  mov eax, ebx
539d7c  call 0x4e3280
539d81  jmp 0x539da1
539d83  mov dl, byte ptr [esp + 8]
539d87  test dl, dl
539d89  je 0x539da1
539d8b  mov edx, 0x1fd8d
539d90  mov eax, dword ptr [esi + 0x44]
539d93  call 0x591348  ; SimTagDictionary::getString
539d98  mov edx, eax
539d9a  mov eax, ebx
539d9c  call 0x4e3280
539da1  cmp eax, -1
539da4  jg 0x539da8
539da6  xor eax, eax
539da8  mov edx, eax
539daa  mov eax, ebx
539dac  call 0x4e3838
539db1  mov eax, dword ptr [esp]
539db4  call 0x4dd3b8
539db9  mov eax, ebx
539dbb  call 0x4e388c
539dc0  mov ecx, eax
539dc2  mov edx, 0x6e465d
539dc7  mov eax, dword ptr [0x6fb57c]
539dcc  call 0x5d43f0  ; CMDConsole::setVariable
539dd1  add esp, 0x10
539dd4  pop ebp
539dd5  pop edi
539dd6  pop esi
539dd7  pop ebx
539dd8  ret 
539dd9  nop 
539dda  nop 
539ddb  nop 
539ddc  push ebx
539ddd  push esi
539dde  push edi
539ddf  push ebp
539de0  add esp, -8
539de3  mov ebp, eax
539de5  mov eax, dword ptr [ebp + 0x58]
539de8  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539ded  mov edx, 0x1fd8c
539df2  call 0x5ba768  ; SimGui::Control::findControlWithTag
539df7  call 0x4dd3a8
539dfc  mov edi, eax
539dfe  mov ebx, dword ptr [ebp + 0x44]
539e01  mov edx, 0x15
539e06  mov eax, ebx
539e08  mov ecx, dword ptr [eax]
539e0a  call dword ptr [ecx + 0x68]
539e0d  mov dword ptr [esp], eax
539e10  mov eax, dword ptr [esp]
539e13  test eax, eax
539e15  je 0x539ec0
539e1b  mov eax, dword ptr [esp]
539e1e  call 0x5ae630
539e23  call 0x55ac80
539e28  xor ebx, ebx
539e2a  mov esi, 0x6e3d6c
539e2f  xor ecx, ecx
539e31  mov edx, dword ptr [esi]
539e33  mov eax, dword ptr [0x6fb57c]
539e38  call 0x5d4420  ; CMDConsole::setBoolVariable
539e3d  inc ebx
539e3e  add esi, 4
539e41  cmp ebx, 4
539e44  jl 0x539e2f
539e46  mov eax, edi
539e48  call 0x4e388c
539e4d  mov edi, eax
539e4f  test edi, edi
539e51  je 0x539ea4
539e53  mov dword ptr [esp + 4], 0x6e3d6c
539e5b  xor ebx, ebx
539e5d  mov esi, 0x6e3d5c
539e62  mov edx, dword ptr [esi]
539e64  mov eax, dword ptr [ebp + 0x44]
539e67  call 0x591348  ; SimTagDictionary::getString
539e6c  push eax
539e6d  push edi
539e6e  call 0x671af8
539e73  add esp, 8
539e76  test eax, eax
539e78  jne 0x539e96
539e7a  mov ecx, dword ptr [esp + 4]
539e7e  mov edx, dword ptr [ecx]
539e80  mov cl, 1
539e82  mov eax, dword ptr [0x6fb57c]
539e87  call 0x5d4420  ; CMDConsole::setBoolVariable
539e8c  mov eax, dword ptr [esp]
539e8f  call 0x5ae470  ; Manager::open
539e94  jmp 0x539ea4
539e96  add dword ptr [esp + 4], 4
539e9b  inc ebx
539e9c  add esi, 4
539e9f  cmp ebx, 4
539ea2  jl 0x539e62
539ea4  test edi, edi
539ea6  je 0x539eac
539ea8  mov ecx, edi
539eaa  jmp 0x539eb1
539eac  mov ecx, 0x6e46cb
539eb1  mov edx, 0x6e46b8
539eb6  mov eax, dword ptr [0x6fb57c]
539ebb  call 0x5d43f0  ; CMDConsole::setVariable
539ec0  pop ecx
539ec1  pop edx
539ec2  pop ebp
539ec3  pop edi
539ec4  pop esi
539ec5  pop ebx
539ec6  ret 
539ec7  nop 
539ec8  push ebx
539ec9  mov ebx, eax
539ecb  push esi
539ecc  push edi
539ecd  push ebp
539ece  add esp, 0xfffffee8
539ed4  mov eax, dword ptr [ebx + 0x58]
539ed7  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539edc  mov edx, 0x1fc7e
539ee1  call 0x5ba768  ; SimGui::Control::findControlWithTag
539ee6  call 0x4dd3a8
539eeb  mov dword ptr [esp], eax
539eee  mov eax, dword ptr [ebx + 0x58]
539ef1  call 0x5b44dc  ; SimGui::Canvas::getContentControl
539ef6  mov edx, 0x1fc80
539efb  call 0x5ba768  ; SimGui::Control::findControlWithTag
539f00  mov dword ptr [esp + 4], eax
539f04  mov eax, dword ptr [esp + 4]
539f08  call 0x4dd3a8
539f0d  mov edi, eax
539f0f  mov eax, edi
539f11  call 0x4e3260
539f16  mov eax, dword ptr [esp]
539f19  call 0x4e388c
539f1e  test eax, eax
539f20  je 0x539fe2
539f26  lea ecx, [esp + 8]
539f2a  lea edx, [esp + 0xc]
539f2e  mov eax, 0x757818
539f33  call 0x569bb8  ; GWDeviceManager::enumerateDevices
539f38  xor ebx, ebx
539f3a  mov eax, dword ptr [esp + 0xc]
539f3e  cmp ebx, eax
539f40  jge 0x539fe2
539f46  mov eax, dword ptr [esp]
539f49  call 0x4e388c
539f4e  mov edx, eax
539f50  mov ecx, ebx
539f52  add ecx, ecx
539f54  lea ecx, [ecx + ecx*2]
539f57  mov eax, dword ptr [esp + 8]
539f5b  mov eax, dword ptr [eax + ecx*8 + 0x10]
539f5f  mov cl, byte ptr [eax]
539f61  cmp cl, byte ptr [edx]
539f63  jne 0x539fd5
539f65  test cl, cl
539f67  je 0x539f7b
539f69  mov cl, byte ptr [eax + 1]
539f6c  cmp cl, byte ptr [edx + 1]
539f6f  jne 0x539fd5
539f71  add eax, 2
539f74  add edx, 2
539f77  test cl, cl
539f79  jne 0x539f5f
539f7b  jne 0x539fd5
539f7d  xor esi, esi
539f7f  jmp 0x539fc2
539f81  mov ecx, ebx
539f83  add ecx, ecx
539f85  lea ecx, [ecx + ecx*2]
539f88  mov ebp, dword ptr [esp + 8]
539f8c  mov ecx, dword ptr [ebp + ecx*8 + 0x1c]
539f90  lea edx, [esi + esi*2]
539f93  mov ecx, dword ptr [ecx + edx*4 + 4]
539f97  push ecx
539f98  mov ecx, dword ptr [esp + 0xc]
539f9c  mov eax, dword ptr [ecx + eax*8 + 0x1c]
539fa0  mov edx, dword ptr [eax + edx*4]
539fa3  push edx
539fa4  push 0x6e46cc
539fa9  lea eax, [esp + 0x24]
539fad  push eax
539fae  call 0x6aad50
539fb3  add esp, 0x10
539fb6  mov eax, edi
539fb8  lea edx, [esp + 0x18]
539fbc  call 0x4e36b0
539fc1  inc esi
539fc2  mov eax, ebx
539fc4  add eax, eax
539fc6  lea eax, [eax + eax*2]
539fc9  mov edx, dword ptr [esp + 8]
539fcd  mov ecx, dword ptr [edx + eax*8 + 0x18]
539fd1  cmp esi, ecx
539fd3  jl 0x539f81
539fd5  inc ebx
539fd6  mov eax, dword ptr [esp + 0xc]
539fda  cmp ebx, eax
539fdc  jl 0x539f46
539fe2  mov edx, 0x6e46d2
539fe7  mov ecx, 0x280
539fec  mov eax, dword ptr [0x6fb57c]
539ff1  call 0x5d4528  ; CMDConsole::getIntVariable
539ff6  mov dword ptr [esp + 0x10], eax
539ffa  mov edx, 0x6e46eb
539fff  mov ecx, 0x1e0
53a004  mov eax, dword ptr [0x6fb57c]
53a009  call 0x5d4528  ; CMDConsole::getIntVariable
53a00e  mov ebx, eax
53a010  mov dword ptr [esp + 0x14], ebx
53a014  push ebx
53a015  mov eax, dword ptr [esp + 0x14]
53a019  push eax
53a01a  push 0x6e4705
53a01f  lea edx, [esp + 0x24]
53a023  push edx
53a024  call 0x6aad50
53a029  add esp, 0x10
53a02c  mov eax, edi
53a02e  lea edx, [esp + 0x18]
53a032  call 0x4e3280
53a037  cmp eax, -1
53a03a  jne 0x53a048
53a03c  mov edx, 0x6e470b
53a041  mov eax, edi
53a043  call 0x4e3280
53a048  mov edx, eax
53a04a  mov eax, edi
53a04c  call 0x4e3838
53a051  mov eax, dword ptr [esp + 4]
53a055  call 0x4dd3b8
53a05a  add esp, 0x118
53a060  pop ebp
53a061  pop edi
53a062  pop esi
53a063  pop ebx
53a064  ret 
53a065  nop 
53a066  nop 
53a067  nop 
53a068  push ebx
53a069  mov ebx, eax
53a06b  push esi
53a06c  push edi
53a06d  push ebp
53a06e  add esp, 0xfffffef8
53a074  mov eax, dword ptr [ebx + 0x58]
53a077  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a07c  mov edx, 0x1ff52
53a081  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a086  mov dword ptr [esp], eax
53a089  mov eax, dword ptr [esp]
53a08c  call 0x4dd3a8
53a091  mov esi, eax
53a093  mov eax, esi
53a095  call 0x4e3260
53a09a  mov edi, 1
53a09f  push edi
53a0a0  push 0x6e4713
53a0a5  lea eax, [esp + 0x10]
53a0a9  push eax
53a0aa  call 0x6aad50
53a0af  add esp, 0xc
53a0b2  mov eax, dword ptr [0x6fb57c]
53a0b7  lea edx, [esp + 8]
53a0bb  call 0x5d44d8  ; CMDConsole::getVariable
53a0c0  mov ebx, eax
53a0c2  mov edx, 0x6e4729
53a0c7  mov eax, dword ptr [0x6fb57c]
53a0cc  call 0x5d44d8  ; CMDConsole::getVariable
53a0d1  mov dword ptr [esp + 4], eax
53a0d5  or ebp, 0xffffffff
53a0d8  jmp 0x53a11c
53a0da  mov edx, ebx
53a0dc  mov eax, esi
53a0de  call 0x4e36b0
53a0e3  mov ecx, dword ptr [esp + 4]
53a0e7  push ecx
53a0e8  push ebx
53a0e9  call 0x671af8
53a0ee  add esp, 8
53a0f1  test eax, eax
53a0f3  jne 0x53a0f8
53a0f5  lea ebp, [edi - 1]
53a0f8  inc edi
53a0f9  push edi
53a0fa  push 0x6e473b
53a0ff  lea eax, [esp + 0x10]
53a103  push eax
53a104  call 0x6aad50
53a109  add esp, 0xc
53a10c  mov eax, dword ptr [0x6fb57c]
53a111  lea edx, [esp + 8]
53a115  call 0x5d44d8  ; CMDConsole::getVariable
53a11a  mov ebx, eax
53a11c  test ebx, ebx
53a11e  je 0x53a126
53a120  mov al, byte ptr [ebx]
53a122  test al, al
53a124  jne 0x53a0da
53a126  mov eax, 0x1ff53
53a12b  call 0x591378  ; SimTagDictionary::getString
53a130  mov edx, eax
53a132  mov eax, esi
53a134  call 0x4e36b0
53a139  test ebp, ebp
53a13b  jge 0x53a147
53a13d  mov eax, esi
53a13f  call 0x4e3504
53a144  mov ebp, eax
53a146  dec ebp
53a147  mov edx, ebp
53a149  mov eax, esi
53a14b  call 0x4e3838
53a150  mov eax, dword ptr [esp]
53a153  call 0x4dd3b8
53a158  add esp, 0x108
53a15e  pop ebp
53a15f  pop edi
53a160  pop esi
53a161  pop ebx
53a162  ret 
53a163  nop 
53a164  push ebx
53a165  mov ebx, eax
53a167  mov eax, dword ptr [ebx + 0x58]
53a16a  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a16f  mov edx, 0x1ff52
53a174  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a179  call 0x4dd3a8
53a17e  call 0x4e388c
53a183  test eax, eax
53a185  je 0x53a18c
53a187  call 0x53a738
53a18c  pop ebx
53a18d  ret 
53a18e  nop 
53a18f  nop 
53a190  push ebx
53a191  push esi
53a192  push edi
53a193  mov esi, eax
53a195  mov eax, dword ptr [esi + 0x58]
53a198  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a19d  mov edx, 0x1fc7e
53a1a2  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a1a7  call 0x4dd3a8
53a1ac  call 0x4e388c
53a1b1  mov edi, eax
53a1b3  test edi, edi
53a1b5  je 0x53a201
53a1b7  mov edx, 0x6e4751
53a1bc  mov eax, dword ptr [esi + 0x44]
53a1bf  mov ecx, dword ptr [eax]
53a1c1  call dword ptr [ecx + 0x6c]
53a1c4  mov ebx, eax
53a1c6  push 0
53a1c8  push 0x47aecc
53a1cd  push 0x40246c
53a1d2  test ebx, ebx
53a1d4  je 0x53a1da
53a1d6  mov eax, dword ptr [ebx]
53a1d8  jmp 0x53a1dc
53a1da  xor eax, eax
53a1dc  push eax
53a1dd  push ebx
53a1de  call 0x6a9464
53a1e3  add esp, 0x14
53a1e6  mov eax, dword ptr [eax + 0x13c]
53a1ec  test eax, eax
53a1ee  je 0x53a201
53a1f0  mov edx, 0x6e475b
53a1f5  mov ecx, edi
53a1f7  mov eax, dword ptr [0x6fb57c]
53a1fc  call 0x5d43f0  ; CMDConsole::setVariable
53a201  pop edi
53a202  pop esi
53a203  pop ebx
53a204  ret 
53a205  nop 
53a206  nop 
53a207  nop 
53a208  push ebx
53a209  add esp, -8
53a20c  mov ebx, eax
53a20e  mov eax, dword ptr [ebx + 0x58]
53a211  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a216  mov edx, 0x1fc80
53a21b  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a220  call 0x4dd3a8
53a225  call 0x4e388c
53a22a  mov ebx, eax
53a22c  mov dword ptr [esp], 0xffffffff
53a233  mov dword ptr [esp + 4], 0xffffffff
53a23b  test ebx, ebx
53a23d  je 0x53a290
53a23f  lea eax, [esp + 4]
53a243  push eax
53a244  lea edx, [esp + 4]
53a248  push edx
53a249  push 0x6e4775
53a24e  push ebx
53a24f  call 0x6aadc4
53a254  add esp, 0x10
53a257  cmp eax, 2
53a25a  jne 0x53a290
53a25c  mov ecx, dword ptr [esp]
53a25f  test ecx, ecx
53a261  jle 0x53a290
53a263  mov eax, dword ptr [esp + 4]
53a267  test eax, eax
53a269  jle 0x53a290
53a26b  mov edx, 0x6e477b
53a270  mov ecx, dword ptr [esp]
53a273  mov eax, dword ptr [0x6fb57c]
53a278  call 0x5d443c  ; CMDConsole::setIntVariable
53a27d  mov edx, 0x6e4794
53a282  mov ecx, dword ptr [esp + 4]
53a286  mov eax, dword ptr [0x6fb57c]
53a28b  call 0x5d443c  ; CMDConsole::setIntVariable
53a290  pop ecx
53a291  pop edx
53a292  pop ebx
53a293  ret 
53a294  push ebx
53a295  push esi
53a296  push edi
53a297  mov esi, eax
53a299  mov eax, dword ptr [esi + 0x58]
53a29c  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a2a1  mov edx, 0x1fc7d
53a2a6  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a2ab  call 0x4dd3a8
53a2b0  call 0x4e388c
53a2b5  mov edi, eax
53a2b7  test edi, edi
53a2b9  je 0x53a305
53a2bb  mov edx, 0x6e47ae
53a2c0  mov eax, dword ptr [esi + 0x44]
53a2c3  mov ecx, dword ptr [eax]
53a2c5  call dword ptr [ecx + 0x6c]
53a2c8  mov ebx, eax
53a2ca  push 0
53a2cc  push 0x47aecc
53a2d1  push 0x40246c
53a2d6  test ebx, ebx
53a2d8  je 0x53a2de
53a2da  mov eax, dword ptr [ebx]
53a2dc  jmp 0x53a2e0
53a2de  xor eax, eax
53a2e0  push eax
53a2e1  push ebx
53a2e2  call 0x6a9464
53a2e7  add esp, 0x14
53a2ea  mov eax, dword ptr [eax + 0x140]
53a2f0  test eax, eax
53a2f2  je 0x53a305
53a2f4  mov edx, 0x6e47b8
53a2f9  mov ecx, edi
53a2fb  mov eax, dword ptr [0x6fb57c]
53a300  call 0x5d43f0  ; CMDConsole::setVariable
53a305  pop edi
53a306  pop esi
53a307  pop ebx
53a308  ret 
53a309  nop 
53a30a  nop 
53a30b  nop 
53a30c  push ebx
53a30d  push esi
53a30e  mov ebx, eax
53a310  mov eax, ebx
53a312  call 0x57f7a4  ; SimObject::onAdd
53a317  test al, al
53a319  jne 0x53a320
53a31b  xor eax, eax
53a31d  pop esi
53a31e  pop ebx
53a31f  ret 
53a320  mov edx, 0x6e47d8
53a325  mov eax, dword ptr [ebx + 0x44]
53a328  mov ecx, dword ptr [eax]
53a32a  call dword ptr [ecx + 0x6c]
53a32d  mov esi, eax
53a32f  test esi, esi
53a331  je 0x53a33b
53a333  lea edx, [esi - 0x150]
53a339  jmp 0x53a33d
53a33b  mov edx, esi
53a33d  mov dword ptr [ebx + 0x58], edx
53a340  push 0
53a342  push 0
53a344  mov edx, 0x6e47e2
53a349  xor ecx, ecx
53a34b  mov eax, dword ptr [0x6fb57c]
53a350  call 0x5d4690  ; CMDConsole::evaluate
53a355  mov al, 1
53a357  pop esi
53a358  pop ebx
53a359  ret 
53a35a  nop 
53a35b  nop 
53a35c  push ebx
53a35d  add esp, 0xffffff00
53a363  xor ebx, ebx
53a365  jmp 0x53a3b8
53a367  mov eax, dword ptr [0x71d3dc]
53a36c  mov edx, dword ptr [eax + ebx*4]
53a36f  mov ecx, dword ptr [edx + 4]
53a372  push ecx
53a373  push 0x6e47f4
53a378  lea eax, [esp + 8]
53a37c  push eax
53a37d  call 0x6aad50
53a382  add esp, 0xc
53a385  push esp
53a386  call 0x6a6894
53a38b  pop ecx
53a38c  mov byte ptr [esp + eax - 4], 0
53a391  push 0x6e4805
53a396  lea edx, [esp + 4]
53a39a  push edx
53a39b  call 0x6a67b8
53a3a0  add esp, 8
53a3a3  push 0
53a3a5  push 0
53a3a7  lea edx, [esp + 8]
53a3ab  xor ecx, ecx
53a3ad  mov eax, dword ptr [0x6fb57c]
53a3b2  call 0x5d4690  ; CMDConsole::evaluate
53a3b7  inc ebx
53a3b8  mov eax, dword ptr [0x71d3d0]
53a3bd  cmp ebx, eax
53a3bf  jl 0x53a367
53a3c1  add esp, 0x100
53a3c7  pop ebx
53a3c8  ret 
53a3c9  nop 
53a3ca  nop 
53a3cb  nop 
53a3cc  push ebx
53a3cd  push esi
53a3ce  mov esi, ecx
53a3d0  mov ebx, eax
53a3d2  mov eax, edx
53a3d4  call 0x5ba980  ; SimGui::Control::getTag
53a3d9  sub eax, 0x1add0
53a3de  jne 0x53a4a6
53a3e4  cmp esi, 0x1adb1
53a3ea  jne 0x53a4a6
53a3f0  mov edx, 0x6e4809
53a3f5  mov eax, dword ptr [0x6fb57c]
53a3fa  call 0x5d44d8  ; CMDConsole::getVariable
53a3ff  jmp 0x53a425
53a401  movsx edx, byte ptr [eax]
53a404  test word ptr [edx*2 + 0x71c592], 0x104
53a40e  jne 0x53a424
53a410  cmp edx, 0x2e
53a413  je 0x53a424
53a415  cmp edx, 0x2d
53a418  je 0x53a424
53a41a  cmp edx, 0x5f
53a41d  je 0x53a424
53a41f  xor eax, eax
53a421  pop esi
53a422  pop ebx
53a423  ret 
53a424  inc eax
53a425  mov dl, byte ptr [eax]
53a427  test dl, dl
53a429  jne 0x53a401
53a42b  mov eax, dword ptr [ebx + 0x58]
53a42e  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a433  mov edx, 0x2316a
53a438  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a43d  mov ebx, eax
53a43f  mov edx, 0x6e481d
53a444  xor ecx, ecx
53a446  mov eax, dword ptr [0x6fb57c]
53a44b  call 0x5d4504  ; CMDConsole::getBoolVariable
53a450  cmp al, 1
53a452  jne 0x53a45b
53a454  mov eax, ebx
53a456  call 0x4c36b0
53a45b  mov edx, 0x6e4842
53a460  mov eax, dword ptr [0x6fb57c]
53a465  call 0x5d44d8  ; CMDConsole::getVariable
53a46a  push eax
53a46b  mov edx, 0x6e482e
53a470  mov eax, dword ptr [0x6fb57c]
53a475  call 0x5d44d8  ; CMDConsole::getVariable
53a47a  mov edx, eax
53a47c  mov eax, ebx
53a47e  pop ecx
53a47f  call 0x4c32a8
53a484  mov edx, 0x6e4854
53a489  mov eax, dword ptr [0x6fb57c]
53a48e  call 0x5d44d8  ; CMDConsole::getVariable
53a493  mov edx, eax
53a495  mov eax, ebx
53a497  call 0x4c33e8
53a49c  mov eax, ebx
53a49e  mov edx, dword ptr [eax]
53a4a0  call dword ptr [edx + 0xd0]
53a4a6  xor eax, eax
53a4a8  pop esi
53a4a9  pop ebx
53a4aa  ret 
53a4ab  nop 
53a4ac  push ebx
53a4ad  mov ebx, eax
53a4af  push esi
53a4b0  push edi
53a4b1  push ebp
53a4b2  mov eax, dword ptr [ebx + 0x58]
53a4b5  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a4ba  mov edx, 0x1fc7d
53a4bf  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a4c4  call 0x4dd3a8
53a4c9  mov esi, eax
53a4cb  mov eax, dword ptr [ebx + 0x58]
53a4ce  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a4d3  mov edx, 0x1fc7e
53a4d8  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a4dd  call 0x4dd3a8
53a4e2  mov edi, eax
53a4e4  mov eax, dword ptr [ebx + 0x58]
53a4e7  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a4ec  mov edx, 0x1fc80
53a4f1  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a4f6  call 0x4dd3a8
53a4fb  mov ebp, eax
53a4fd  mov eax, dword ptr [ebx + 0x58]
53a500  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a505  mov edx, 0x1fd8c
53a50a  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a50f  call 0x4dd3a8
53a514  mov ebx, eax
53a516  mov eax, esi
53a518  call 0x4e388c
53a51d  mov ecx, eax
53a51f  mov edx, 0x6e4868
53a524  mov eax, dword ptr [0x6fb57c]
53a529  call 0x5d43f0  ; CMDConsole::setVariable
53a52e  mov eax, edi
53a530  call 0x4e388c
53a535  mov ecx, eax
53a537  mov edx, 0x6e487e
53a53c  mov eax, dword ptr [0x6fb57c]
53a541  call 0x5d43f0  ; CMDConsole::setVariable
53a546  mov eax, ebp
53a548  call 0x4e388c
53a54d  mov ecx, eax
53a54f  mov edx, 0x6e4898
53a554  mov eax, dword ptr [0x6fb57c]
53a559  call 0x5d43f0  ; CMDConsole::setVariable
53a55e  mov eax, ebx
53a560  call 0x4e388c
53a565  mov ecx, eax
53a567  mov edx, 0x6e48b1
53a56c  mov eax, dword ptr [0x6fb57c]
53a571  call 0x5d43f0  ; CMDConsole::setVariable
53a576  pop ebp
53a577  pop edi
53a578  pop esi
53a579  pop ebx
53a57a  ret 
53a57b  nop 
53a57c  push ebx
53a57d  mov ebx, eax
53a57f  push esi
53a580  push edi
53a581  push ebp
53a582  add esp, -0x14
53a585  mov eax, dword ptr [ebx + 0x58]
53a588  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a58d  mov edx, 0x1fc7d
53a592  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a597  mov esi, eax
53a599  mov eax, esi
53a59b  call 0x4dd3a8
53a5a0  mov edi, eax
53a5a2  mov eax, dword ptr [ebx + 0x58]
53a5a5  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a5aa  mov edx, 0x1fc7e
53a5af  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a5b4  mov ebp, eax
53a5b6  mov eax, ebp
53a5b8  call 0x4dd3a8
53a5bd  mov dword ptr [esp], eax
53a5c0  mov eax, dword ptr [ebx + 0x58]
53a5c3  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a5c8  mov edx, 0x1fc80
53a5cd  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a5d2  mov dword ptr [esp + 4], eax
53a5d6  mov eax, dword ptr [esp + 4]
53a5da  call 0x4dd3a8
53a5df  mov dword ptr [esp + 8], eax
53a5e3  mov eax, dword ptr [ebx + 0x58]
53a5e6  call 0x5b44dc  ; SimGui::Canvas::getContentControl
53a5eb  mov edx, 0x1fd8c
53a5f0  call 0x5ba768  ; SimGui::Control::findControlWithTag
53a5f5  mov dword ptr [esp + 0xc], eax
53a5f9  mov eax, dword ptr [esp + 0xc]
53a5fd  call 0x4dd3a8
53a602  mov dword ptr [esp + 0x10], eax
53a606  mov edx, 0x6e48c6
53a60b  mov eax, dword ptr [0x6fb57c]
53a610  call 0x5d44d8  ; CMDConsole::getVariable
53a615  mov edx, eax
53a617  mov eax, edi
53a619  call 0x4e3280
53a61e  test eax, eax
53a620  jl 0x53a632
53a622  mov edx, eax
53a624  mov eax, edi
53a626  call 0x4e3838
53a62b  mov eax, esi
53a62d  call 0x4dd3b8
53a632  mov edx, 0x6e48dc
53a637  mov eax, dword ptr [0x6fb57c]
53a63c  call 0x5d44d8  ; CMDConsole::getVariable
53a641  mov edx, eax
53a643  mov eax, dword ptr [esp]
53a646  call 0x4e3280
53a64b  test eax, eax
53a64d  jl 0x53a660
53a64f  mov edx, eax
53a651  mov eax, dword ptr [esp]
53a654  call 0x4e3838
53a659  mov eax, ebp
53a65b  call 0x4dd3b8
53a660  mov eax, ebx
53a662  call 0x539ec8
53a667  mov eax, ebx
53a669  call 0x53a190
53a66e  mov edx, 0x6e48f6
53a673  mov eax, dword ptr [0x6fb57c]
53a678  call 0x5d44d8  ; CMDConsole::getVariable
53a67d  mov edx, eax
53a67f  mov eax, dword ptr [esp + 8]
53a683  call 0x4e3280
53a688  test eax, eax
53a68a  jl 0x53a6a0
53a68c  mov edx, eax
53a68e  mov eax, dword ptr [esp + 8]
53a692  call 0x4e3838
53a697  mov eax, dword ptr [esp + 4]
53a69b  call 0x4dd3b8
53a6a0  mov eax, ebx
53a6a2  call 0x53a208
53a6a7  mov edx, 0x6e490f
53a6ac  mov eax, dword ptr [0x6fb57c]
53a6b1  call 0x5d44d8  ; CMDConsole::getVariable
53a6b6  mov edx, eax
53a6b8  mov eax, dword ptr [esp + 0x10]
53a6bc  call 0x4e3280
53a6c1  test eax, eax
53a6c3  jl 0x53a6d9
53a6c5  mov edx, eax
53a6c7  mov eax, dword ptr [esp + 0x10]
53a6cb  call 0x4e3838
53a6d0  mov eax, dword ptr [esp + 0xc]
53a6d4  call 0x4dd3b8
53a6d9  add esp, 0x14
53a6dc  pop ebp
53a6dd  pop edi
53a6de  pop esi
53a6df  pop ebx
53a6e0  ret 
53a6e1  nop 
53a6e2  nop 
53a6e3  nop 
53a6e4  mov ecx, 0x6e493a
53a6e9  mov edx, 0x6e4924
53a6ee  mov eax, dword ptr [0x6fb57c]
53a6f3  call 0x5d43f0  ; CMDConsole::setVariable
53a6f8  mov ecx, 0x6e4955
53a6fd  mov edx, 0x6e493b
53a702  mov eax, dword ptr [0x6fb57c]
53a707  call 0x5d43f0  ; CMDConsole::setVariable
53a70c  mov ecx, 0x6e496f
53a711  mov edx, 0x6e4956
53a716  mov eax, dword ptr [0x6fb57c]
53a71b  call 0x5d43f0  ; CMDConsole::setVariable
53a720  mov ecx, 0x6e4985
53a725  mov edx, 0x6e4970
53a72a  mov eax, dword ptr [0x6fb57c]
53a72f  call 0x5d43f0  ; CMDConsole::setVariable
53a734  ret 
53a735  nop 
53a736  nop 
53a737  nop 
53a738  push ebx
53a739  push esi
53a73a  push edi
53a73b  add esp, 0xffffff00
53a741  mov edi, eax
53a743  test edi, edi
53a745  je 0x53a818
53a74b  mov esi, 1
53a750  push esi
53a751  push 0x6e4986
53a756  lea eax, [esp + 8]
53a75a  push eax
53a75b  call 0x6aad50
53a760  add esp, 0xc
53a763  mov eax, dword ptr [0x6fb57c]
53a768  mov edx, esp
53a76a  call 0x5d44d8  ; CMDConsole::getVariable
53a76f  mov ebx, eax
53a771  jmp 0x53a7d6
53a773  push ebx
53a774  push edi
53a775  call 0x671af8
53a77a  add esp, 8
53a77d  test eax, eax
53a77f  jne 0x53a7b4
53a781  push esi
53a782  push 0x6e499c
53a787  lea eax, [esp + 8]
53a78b  push eax
53a78c  call 0x6aad50
53a791  add esp, 0xc
53a794  mov edx, esp
53a796  mov eax, dword ptr [0x6fb57c]
53a79b  call 0x5d44d8  ; CMDConsole::getVariable
53a7a0  push 0
53a7a2  push 0
53a7a4  mov cl, 1
53a7a6  mov edx, eax
53a7a8  mov eax, dword ptr [0x6fb57c]
53a7ad  call 0x5d4690  ; CMDConsole::evaluate
53a7b2  jmp 0x53a7e0
53a7b4  inc esi
53a7b5  push esi
53a7b6  push 0x6e49b6
53a7bb  lea edx, [esp + 8]
53a7bf  push edx
53a7c0  call 0x6aad50
53a7c5  add esp, 0xc
53a7c8  mov eax, dword ptr [0x6fb57c]
53a7cd  mov edx, esp
53a7cf  call 0x5d44d8  ; CMDConsole::getVariable
53a7d4  mov ebx, eax
53a7d6  test ebx, ebx
53a7d8  je 0x53a7e0
53a7da  mov al, byte ptr [ebx]
53a7dc  test al, al
53a7de  jne 0x53a773
53a7e0  test ebx, ebx
53a7e2  je 0x53a7fd
53a7e4  mov dl, byte ptr [ebx]
53a7e6  test dl, dl
53a7e8  je 0x53a7fd
53a7ea  mov edx, 0x6e49cc
53a7ef  mov ecx, ebx
53a7f1  mov eax, dword ptr [0x6fb57c]
53a7f6  call 0x5d43f0  ; CMDConsole::setVariable
53a7fb  jmp 0x53a818
53a7fd  mov eax, 0x1ff53
53a802  call 0x591378  ; SimTagDictionary::getString
53a807  mov ecx, eax
53a809  mov edx, 0x6e49de
53a80e  mov eax, dword ptr [0x6fb57c]
53a813  call 0x5d43f0  ; CMDConsole::setVariable
53a818  add esp, 0x100
53a81e  pop edi
53a81f  pop esi
53a820  pop ebx
53a821  ret 
53a822  nop 
53a823  nop 
53a824  add eax, -0x4c
53a827  jmp 0x5386e4  ; SimGui::OptionsDelegate::vfunc_32
