# RWFuzz

素人の手作業コーディングによる、温かみの有るFuzzer

## 現時点の進捗
- black box fuzzerとしての実装
- target側の計装機構の実装
- coverage取得機構の実装
- bitmapによるcoverage guided fuzzing
- corpusの実装
- preprocessの実装
- ファイルの分割
- 各ソースファイルのincludeの整理整頓

## TODO
- inputの親子関係の記録
- stdinからの入力以外への対応
- timeoutの実装


## 余力があったらやりたい
- fork serverによる高速化
- より高度なschedule algorithmの実装
- トリアージ機構(stack traceなど)の実装
- fuzz blockerに向けた対策
