package raw

import (
	"os"
	"path/filepath"
	"time"

	"github.com/xeeynamo/ff7-decomp/tools/builder/assets"
)

// Raw embeds bytes as they are. The data type of splat writes whole words
// only, so a file whose size is not a multiple of 4 ends with a raw row that
// holds the last bytes (MAGIC angermax, carel and kujata).
type Raw struct{}

func assetPath(m assets.Metadata) string {
	return filepath.Join(m.AssetDir, m.Name+".bin")
}

func asmPath(m assets.Metadata) string {
	return filepath.Join(m.AsmDataDir, m.Symbol+".s")
}

func (Raw) Extract(m assets.Metadata) error {
	if err := os.MkdirAll(m.AssetDir, 0755); err != nil {
		return err
	}
	if err := os.WriteFile(assetPath(m), m.Data[m.Start:m.End], 0644); err != nil {
		return err
	}
	if err := os.MkdirAll(m.AsmDataDir, 0755); err != nil {
		return err
	}
	contents := ".include \"macro.inc\"\n\n.section .data, \"wa\"\n\nglabel " + m.Symbol + "\n.incbin \"" + assetPath(m) + "\"\n"
	return os.WriteFile(asmPath(m), []byte(contents), 0644)
}

func (Raw) Timestamp(m assets.Metadata) time.Time {
	assetInfo, err := os.Stat(assetPath(m))
	if err != nil {
		return time.Time{}
	}
	asmInfo, err := os.Stat(asmPath(m))
	if err != nil {
		return time.Time{}
	}
	ts := assetInfo.ModTime()
	if asmInfo.ModTime().Before(ts) {
		ts = asmInfo.ModTime()
	}
	return ts
}

func (Raw) Build(m assets.Metadata) []assets.BuildStep {
	return nil
}

func (Raw) SplatEntry(m assets.Metadata) map[string]any {
	return map[string]any{
		"start":   m.Start,
		"type":    "databin",
		"kind":    "raw",
		"name":    m.Symbol,
		"extract": false,
	}
}
