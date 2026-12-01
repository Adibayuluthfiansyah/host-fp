# Universal Host Fingerprinting & Defensive Research Framework

**Design baseline 1.0 | 2026-12-01 | M0–M7 consolidated**  
**Status:** design proposed for implementation; runtime feasibility unverified.  
**Owner:** developer / lab operator. **Architectural decisions:** delegated to research architect.

## Executive summary

Build a transparent, local-first device inventory and security research framework using C17 and Rust. One portable contract, separate native binaries for Linux, Windows and macOS. Start on Kali x86-64; expand only after evidence. Measure metadata exposure, profile similarity, and defensive visibility while keeping operating-system protections enabled. A separate synthetic-transfer experiment measures egress controls; no real host profile is sent by the project. This design deliberately separates inventory from transfer and does not implement a covert payload.

## M0 — Research and threat model

### Objectives and questions

- OBJ-01: establish which approved inventory attributes are accessible to a normal user.
- OBJ-02: compare semantics and availability across operating systems and architectures.
- OBJ-03: measure local profile stability and collisions using consented lab samples.
- OBJ-04: measure endpoint and network observability, separately from prevention.
- OBJ-05: compare C resource handling with Rust validation and analysis.
- OBJ-06: test synthetic egress prevention and document residual risk.

Threat reference: MITRE ATT&CK T1082 (system information discovery). Enumeration is dual-use; inventory activity alone does not establish malicious intent. Unauthorized discovery and outbound disclosure are the modeled threats, not features to deploy. Assume an explicitly launched standard-user process on an authorized endpoint. No initial access, persistence, remote execution, privilege escalation, evasion, security product probing for bypass, or guest-to-host escape. Do not collect credentials, file contents, user identifiers, hardware serials, MAC/IP addresses, browser data, security product inventories or other persistent identifiers. Richer categories from earlier brainstorming (firmware, services, peripherals, detailed security state) are research questions, not MVP collector requirements; evaluate them via independent authorized administrative reports rather than automatic harvesting.

### Invariants

| ID | Requirement |
|---|---|
| I01 | Existing OS security controls remain enabled; no exclusions or policy relaxation. |
| I02 | Collector executes with ordinary user rights, explicitly launched, read-only toward OS configuration. |
| I03 | Collector and analyzer have no network functionality; no IPC to transfer simulator. |
| I04 | Simulator accepts only built-in synthetic fixtures; no arbitrary files or real profile input. |
| I05 | No automatic persistence, remote commands, or hidden background activity. |
| I06 | Respect denied access; preserve status, never retry via a different privilege path. |
| I07 | Lab operator authorizes targets; host and guest remain distinct trust boundaries. |
| I08 | Observer is independent; self-reported events are not independent evidence. |
| I09 | Any invariant violation invalidates the experiment and stops the run. |

Security-on means preserve the installed baseline, not claim every platform has identical controls. Windows Defender/UAC/firewall/SmartScreen, macOS SIP/TCC/Gatekeeper/XProtect, and Linux distro-configured LSM/firewall/ASLR remain as configured; record baseline using operator observations. Missing protection is documented; no weakening to obtain a result.

## M1 — Architecture

```mermaid
flowchart TD
 A[Operator explicit launch] --> B[C native inventory adapter]
 B --> C[Bounded typed results]
 C --> D[Local JSON snapshot]
 D --> E[Rust validator and profile comparison]
 E --> F[Local report]
 G[Built-in synthetic fixture] --> H[Independent lab transfer experiment]
 H --> J[Isolated lab receiver]
 K[Independent endpoint and network observer] --> L[Defensive evidence report]
 J --> L
 F --> M[Operator review]
 L --> M
```

No data path from D/E/F to G/H/J. The lab experiment can use a standard, operator-approved test utility rather than a custom network payload. No shared writable directories between collector and simulator. Use an isolated test network, no public destination. Keep the collector usable offline.

| Component | Responsibility | Contract |
|---|---|---|
| CLI | Explicit collect action, help/version | Reject unknown arguments; no silent background mode |
| Platform adapter | Approved basic inventory | Return typed status/value; no subprocess fallback |
| Core | Lifecycle, limits, result aggregation | Every expected field has one result |
| Writer | Local versioned JSON | Bounded output, no partial final file |
| Rust validator | Parse and check schema | Reject malformed, duplicate, oversized or unknown fields |
| Rust comparison | Local coarse-profile similarity | No globally persistent device ID |
| Observer | Collect independent authorized evidence | Report availability and sensor limitations |
| Lab experiment | Synthetic transfer test | Fixed fixture only, separate process and network scope |
| Reporter | Aggregate local metrics | No claims without evidence |

### Execution lifecycle

Initialize -> validate arguments and output location -> identify supported build target -> read approved fields -> normalize -> write snapshot locally -> cleanup -> exit. Analyzer is invoked explicitly after collection. Unsupported platform fails clearly. Denied access yields a missing value with status, not escalation. Fatal allocation/I/O failures terminate safely and do not publish a complete snapshot.

### Engineering constraints

C17, CMake (require standard, no silent downgrade), GCC/Clang on Linux, MSVC or clang-cl on Windows, Apple Clang on macOS. Rust stable pinned per repository, Cargo lockfile, serde/serde_json with strict validation. Use an established JSON writer rather than ad hoc escaping. Prefer separate executables and JSON boundary over FFI initially; FFI is an optional later learning exercise. Native builds for each target; cross compilation does not demonstrate runtime compatibility. CI compile/test matrix, no real snapshots committed. No kernel drivers. Avoid shell commands in collector. Use checked integer arithmetic, bounded allocations, explicit ownership and cleanup; handle native error codes immediately. Treat all input as untrusted.

Proposed initial resource limits (targets, not measured): snapshot <= 256 KiB; string <= 256 UTF-8 bytes; run <= 10 s under normal lab load; no more than 16 approved attributes; peak RSS target <= 32 MiB for collector. Timeout enforced by lab supervisor where needed. Do not hide delays or failures.

### Repository plan

```text
collector/{include,core,platform/{linux,windows,macos},tests}/
analyzer/{src,tests}/
schema/
lab/{fixtures,experiments}/
defense/
verification/
docs/
CMakeLists.txt
Cargo.toml
DESIGN.MD
README.md
```

### CLI contract (proposed, not implemented)

`inventory --help`, `inventory --version`, `inventory collect --output <local-path>`; `analyzer validate <snapshot>`, `analyzer compare <snapshot-a> <snapshot-b>`. Explicit output path; refuse overwrite by default; use private file permissions where supported; do not follow unsafe output links. Exit 0 complete (including documented unavailable fields), 2 invalid arguments, 3 unsupported platform, 4 fatal collection/output error, 5 invalid input schema. Partial results have explicit status and are not silently converted to success values.

## M2 — OS capability matrix

Documentation-backed candidates below are not runtime-verified. Only basic inventory fields enter MVP. Each field is collected once using a documented public interface. Linux procfs semantics may differ in containers; VM measurements describe guest-visible resources. Windows emulation may affect architecture reporting; macOS Intel and Apple Silicon require native validation.

| Attribute | Linux | Windows | macOS | Evidence status |
|---|---|---|---|---|
| OS family | Native build target | Native build target | Native build target | Design |
| Process architecture | Build target | Build target | Build target | Design |
| Logical CPU count | POSIX sysconf candidate | GetSystemInfo candidate | sysctl hw.ncpu candidate (maximum available this boot; not necessarily active) | Candidate |
| Memory total bytes | procfs MemTotal (usable memory, not necessarily installed) | GlobalMemoryStatusEx ullTotalPhys | sysctl hw.memsize (physical memory) | Documented, semantics differ |
| CPU count semantics | Online vs configured must be labeled | Processor group scope must be labeled | Boot maximum must be labeled | Unverified |
| OS version | Operator-provided lab manifest initially | Operator-provided lab manifest initially | Operator-provided lab manifest initially | Design |
| GPU/storage/firmware/peripheral | Independent operator inventory | Same | Same | Deferred |
| Process/service/security metadata | Independent observer only | Same | Same | Outside collector MVP |

Avoid treating Windows GetNativeSystemInfo as authoritative under all emulation scenarios; Microsoft documents architecture-dependent behavior. Do not equate memory quantities with physical installed RAM across OSes. Compare only matching semantic kinds. Do not infer physical hardware from QEMU guest information. Additional OS targets require separate capability review. Actual target matrix: Kali x86-64 first; Windows 11 x86-64 second; macOS ARM64 on supported Apple hardware third; other combinations optional. No access to Windows/macOS lab has been confirmed.

## M3 — Universal data schema

JSON UTF-8, schema version 1.0; strict types. No unknown fields or duplicate keys. All numeric quantities nonnegative integers <= 2^53-1 for interoperability. No NaN or floating point in inventory. Field names stable, units explicit, no hostnames or real identifiers. Snapshot/run labels are random or operator-chosen experiment labels and never treated as device identity.

Synthetic example:

```json
{
  "schema_version": "1.0",
  "run_label": "lab-run-001",
  "platform": "linux",
  "process_arch": "x86_64",
  "attributes": {
    "cpu_count": {"status":"SUCCESS","value":4,"unit":"count","kind":"online","source":"native_api"},
    "memory_total": {"status":"SUCCESS","value":4294967296,"unit":"bytes","kind":"usable","source":"native_api"}
  }
}
```

Mandatory top-level fields: schema_version, run_label, platform, process_arch, attributes. Platform enum linux/windows/macos; architecture x86_64/arm64/unknown. Attributes exactly cpu_count and memory_total in MVP. Result fields status, value, unit, kind, source; optional error_class (bounded enum, no raw sensitive paths). Source enum native_api/procfs/operator_manifest/none. CPU kind online/configured/boot_max/group_scoped/unknown; memory kind usable/physical/unknown. Units count/bytes respectively. SUCCESS requires valid positive integer and non-unknown kind; other statuses use null value (PARTIAL likewise null in MVP). Never conflate missing and zero. Status enum SUCCESS, ACCESS_DENIED, UNSUPPORTED, NOT_AVAILABLE, PARTIAL, TIMEOUT, INCONSISTENT, BLOCKED_BY_POLICY, UNKNOWN. Policy block requires independent evidence; otherwise access denied or unknown. Exact API provenance can be documented in adapter tests without exporting machine-specific paths.

Schema major changes break compatibility; reject unknown major versions. Minor additive changes require explicit validator update. Test fixture files must be synthetic and labeled as such. Real snapshots stay outside repository, protected by OS access controls; default retention proposed 7 days, operator deletes after experiment. No automatic upload.

## M4 — Fingerprint specification

Use coarse local profile comparison, not globally unique hardware tracking. Compare matching platform/architecture and matching semantic kinds of CPU count and memory total. Report comparable field count, equal field count, and similarity = equal/comparable when comparable > 0; otherwise unavailable. Include reasons for skipped fields. Do not claim identity or probabilistic confidence from this score. A score of 1 means only equal observed attributes. Never include persistent serials, identifiers, or secret-derived values. No cross-user or cross-organization correlation. For ground truth use operator-assigned lab device labels kept separate from collector output.

Experiments: repeated run, reboot, approved resource resize, OS update, two distinct lab devices with same coarse configuration. Measure stability as fraction of same-device pairs with equal comparable profile; collision rate as fraction of distinct-device pairs with equal comparable profile. Report numerator, denominator, unavailable pairs and sample size. Small VM samples cannot establish population uniqueness. Test synthetic profile pairs before real lab snapshots.

## M5 — Lab and defense architecture

Kali VM under QEMU/KVM is the starting point, not assumed currently running or configured identically to earlier sessions. Verify VM ownership, current guest build, network isolation, protection state and available resources before each experiment. No guest-to-host discovery. Windows/macOS availability is an open dependency.

Research modes: A baseline security-on inventory; B same baseline plus authorized independent observer; C synthetic-only network experiment; D additional defensive hardening (never weaken baseline). Separate mode results; instrumentation can alter performance and visibility. Prefer snapshots or disposable test guests for reproducibility; record changes and restoration procedure.

Network experiment: use a fixed harmless synthetic marker with no host data, a lab-only receiver and an independently observed allow/deny policy. Operator explicitly initiates each test. Validate isolation and destination ownership first. No public network routing, covert channels, retries to bypass denial, or arbitrary file ingestion. Denial is a valid outcome. Record expected policy, observer event, receiver receipt or lack thereof; lack of receipt alone does not prove prevention.

| Platform | Defensive observation candidates | Limitations |
|---|---|---|
| Linux | Authorized audit logs, system logs, external network observation | Default logging may not capture reads; configuration varies |
| Windows | Security auditing, Defender logs, optional Sysmon | Event coverage depends on configured policy; no alert is not proof of no activity |
| macOS | Unified Logging, approved Endpoint Security observer | Entitlements/permissions and event availability limit observation |
| Network | Lab firewall logs, Wireshark/Zeek | Packet observation alone cannot attribute intent or guarantee process identity |

Defensive recommendations: least privilege, application allowlisting where suitable, sandboxing, explicit egress policy, DLP for sensitive information, independent telemetry correlation. Test using benign fixtures and authorized controls. Avoid claiming that routine inventory alone is malicious. Detection result states: OBSERVED, ALERTED, PREVENTED, NOT_OBSERVED, INCONCLUSIVE; retain evidence for each. Record sensor health and timestamp alignment.

## M6 — Verification specification

| ID | Test | Acceptance |
|---|---|---|
| V01 | Native compile and unit tests | All pass on target compiler |
| V02 | Valid fixture | Strict parser accepts expected schema |
| V03 | Malformed/oversized/duplicate fields | Reject without crash |
| V04 | Denied/unavailable read | Explicit status; no bypass or escalation |
| V05 | Unit conversion and overflow | Correct values or explicit failure |
| V06 | Output failure | No complete snapshot published |
| V07 | Resource cleanup | No leaked handles or sanitizer findings |
| V08 | Standard-user launch | No elevation prompt required by collector |
| V09 | Security baseline | Before/after evidence shows no weakening |
| V10 | Offline operation | No network required; observer checks collector has no outbound activity |
| V11 | Synthetic equal/different profiles | Expected comparison and skipped-field reasons |
| V12 | Incompatible semantics | Excluded from comparison |
| V13 | Synthetic transfer allowed | Authorized receiver receipt and observation recorded |
| V14 | Synthetic transfer denied | Independent policy evidence; no bypass attempts |
| V15 | Observer failure | INCONCLUSIVE, never false PASS |
| V16 | No real-data simulator input | Interface and tests confirm rejection/no data path |
| V17 | Repeated runs/reboot | Stability numerator/denominator reported |
| V18 | Distinct same-config profiles | Collision documented, no identity claim |
| V19 | Native platform validation | Each OS/architecture independently tested |
| V20 | Retention and privacy | No real profiles in repository or simulator |

All tests currently NOT_RUN. Gate for Linux MVP: V01–V18 and V20 applicable cases pass; V19 Linux target passes. Cross-platform release requires V19 for each claimed target plus applicable suite. Do not require high exposure or successful transfer to declare research valid. An expected policy denial can pass the relevant test. Use ASan/UBSan where available, compiler warnings as errors in CI, static analysis and parser fuzz testing. No production release with known critical defects.

Metrics: accessible/applicable fields (report unsupported separately), collection latency median and p95, peak RSS, binary size, profile stability/collision, observer coverage = observed labeled events / applicable labeled events, detection recall = alerts for positive trials / positive trials, false-positive rate = alerted benign trials / benign trials, prevention rate = independently confirmed blocked trials / applicable denied-policy trials. Report sample counts; zero denominator = unavailable. Proposed 30 repeated runs per available condition for exploratory performance, not statistical guarantee. Record run label, build revision, OS manifest, architecture, security baseline, expected outcome, observed outcome, artifact reference and reviewer. No fabricated evidence.

## M7 — Design review and decision register

| ID | Decision | Rationale |
|---|---|---|
| D01 | Security-on locked | Realistic boundary measurement |
| D02 | C17 native collector | Learning and portability |
| D03 | Rust analyzer | Typed validation and memory safety |
| D04 | JSON process boundary | Simpler ownership than FFI |
| D05 | Linux first | Existing lab |
| D06 | No networking in real collector | Prevent unintended disclosure |
| D07 | Separate fixed synthetic experiment | Defensive testing without real-data transfer |
| D08 | Coarse similarity not device identity | Privacy and honest semantics |
| D09 | Independent observer | Evidence integrity |
| D10 | Minimal MVP fields | Limit scope and establish portability first |
| D11 | Native builds before claims | Cross compilation not runtime proof |
| D12 | No root/admin requirement for collector | Respect default privileges |

Risk register: C memory corruption (sanitizers, bounded input); exposure of real metadata (local files, access controls, retention); misleading fingerprints (coarse score, explicit semantics); observer blind spots (inconclusive state); VM/bare-metal mismatch (separate results); unavailable Apple/Windows labs (defer support claims); scope creep (review additions); inadvertent network leakage (separation and isolation); OS updates (version-specific retest).

Design consistency review: local data boundary defined; schema and comparison agree; unsupported conditions explicit; verification mapped to core invariants; platform dependencies open. No build or live experiment performed. M7 status: design baseline ready for owner review, not independently verified or runtime-frozen. Owner can approve initial implementation without claiming all platforms work. Live network experiment requires separate authorization and isolation check.

## M8 — Implementation handover

| Order | Work package | Output / gate |
|---|---|---|
| 1 | Repository scaffold and toolchain | CMake/Cargo skeleton; native hello-world and CI |
| 2 | C types, status, ownership | Unit tests for result lifecycle |
| 3 | Synthetic schema fixtures | Positive/negative fixtures and strict contract |
| 4 | Rust validator | V02/V03/V05/V12 fixtures |
| 5 | Linux basic inventory adapter | Native standard-user reads; error tests |
| 6 | Local JSON writer and CLI | V06/V07/V08/V10 |
| 7 | Rust local comparison | V11/V17/V18 |
| 8 | Linux baseline verification | Security-on evidence and MVP review |
| 9 | Windows adapter | Native build and independent tests |
| 10 | macOS adapter | Native build and independent tests |
| 11 | Separate lab defense experiments | V13–V16, only after explicit lab authorization |
| 12 | Final report | Per-platform support claims backed by evidence |

First coding task: scaffold only, then result model and synthetic tests. Do not start by writing a network sender. Learn C structs, enums, ownership, checked arithmetic, error handling and test harnesses; then Rust enums, Result, serde validation and safe comparison. Optional later FFI exercise uses synthetic values only and explicit ABI/ownership contracts.

## References and verification limits

Documentation consulted on 2026-12-01:

- MITRE ATT&CK T1082: https://attack.mitre.org/techniques/T1082/ — threat taxonomy and detection context.
- Linux kernel procfs documentation: https://docs.kernel.org/filesystems/proc.html — procfs and memory information.
- Microsoft GetNativeSystemInfo: https://learn.microsoft.com/en-us/windows/win32/api/sysinfoapi/nf-sysinfoapi-getnativesysteminfo — emulation caveats.
- Microsoft GlobalMemoryStatusEx: https://learn.microsoft.com/en-us/windows/win32/api/sysinfoapi/nf-sysinfoapi-globalmemorystatusex — memory query contract.
- Microsoft system information functions: https://learn.microsoft.com/en-us/windows/win32/sysinfo/system-information-functions — documented interface catalog.
- Apple XNU sysctl definitions: https://github.com/apple-oss-distributions/xnu/blob/main/libkern/libkern/sysctl.h — hardware selector semantics; source definitions do not prove availability on every deployed OS.
- CMake C_STANDARD: https://cmake.org/cmake/help/latest/prop_tgt/C_STANDARD.html — C17 build configuration.

Further documentation to review during platform verification: Apple Endpoint Security developer documentation, Microsoft audit policy and Sysmon documentation, POSIX sysconf semantics, Rust serde documentation. No direct lab access, runtime measurements, compiler tests, or complete per-version API validation were performed for this design. All resource targets and sample counts are proposed engineering choices, not measured outcomes.
