# RWFuzz

素人の手作業コーディングによる、温かみの有る伝統工芸品のようなFuzzer

## 現時点の進捗
- black box fuzzerとしての実装
- greybox fuzzerとしての実装に向けた計装機構の実装
- coverage取得機構の実装

## TODO
- greybox fuzzerとしての実装
- inputの親子関係の記録
- bitmapによるcoverage guided fuzzing
- stdinからの入力以外への対応
- corpusの実装
- preprocessの実装
- timeoutの実装

## 余力があったらやりたい
- fork serverによる高速化
- より高度なschedule algorithmの実装
- トリアージ機構(stack traceなど)の実装
- fuzz blockerに向けた対策
