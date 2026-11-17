param([string]$In, [string]$Out)
# Copies the first data track of a raw 2352-byte CD image into a 2048-byte ISO. Reads $In only.
Add-Type -TypeDefinition @"
using System; using System.IO;
public static class B2I {
  public static long Run(string inp, string outp) {
    byte[] sync = {0,255,255,255,255,255,255,255,255,255,255,0};
    using (var fi = new FileStream(inp, FileMode.Open, FileAccess.Read, FileShare.Read, 1<<20))
    using (var fo = new FileStream(outp, FileMode.Create, FileAccess.Write, FileShare.None, 1<<20)) {
      byte[] s = new byte[2352]; long n = 0; int off = -1;
      while (fi.Read(s, 0, 2352) == 2352) {
        bool ok = true; for (int i = 0; i < 12; i++) if (s[i] != sync[i]) { ok = false; break; }
        if (!ok) break;
        if (off < 0) off = (s[15] == 2) ? 24 : 16;
        fo.Write(s, off, 2048); n++;
      }
      return n;
    }
  }
}
"@
$n = [B2I]::Run($In, $Out)
"$In -> $Out : $n sectors"
